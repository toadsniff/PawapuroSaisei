#include "librecomp/game.hpp"
#include "funcs.h"
#include "keys.h"
#include "view.hpp"
#ifdef WITH_GDI
#include "gdi.hpp"
#endif
#include <cstring>
#include <cstdio>
#include <fstream>
#include <atomic>
#include <cstdlib>
#include <chrono>
#include <thread>
std::atomic_bool exited=false,started=false;
moodycamel::LightweightSemaphore graphics_shutdown_ready;
bool ultramodern::is_game_started(){return started;}
bool recomp::sram_allowed(){return true;}
void reset_sram();
void check_sram(uint8_t*,unsigned,unsigned,unsigned);
static std::atomic_uint dma=0,audio=0,frames=0;
static std::atomic_bool overlay=false;
static bool pad;
static std::atomic_uint active=0;
static uint8_t *ram;
[[noreturn]] static void stop(unsigned reason,unsigned pc){
 fprintf(stderr,"STOP %u at %08x DMA=%u tasks=%u frames=%u\n",reason,pc,dma.load(),audio.load(),frames.load());
 std::_Exit(reason);
}
static void load_bank(unsigned src,unsigned dest,unsigned size){
 static unsigned base,needed,done;
 if(dest==0x1ed730){
   base=src;needed=done=0;active=0;
#define BANK(rom,n) if(src==rom)needed=n;
#include "banks.inc"
#undef BANK
   if(!needed)stop(94,src);
 }
 if(needed && done<needed && dest==0x1ed730+done){
   if(src!=base+done||size>needed-done)stop(95,src);
   done+=size;
   if(done==needed){active=base;printf("BANK %08x %u at %u\n",base,done,frames.load());}
 }
}
extern "C" void switch_error(const char* func,uint32_t pc,uint32_t jt){fprintf(stderr,"switch %s\n",func);stop(76,pc);}
#define GUARD(name,addr) extern "C" void name(uint8_t*,recomp_context*){stop(75,addr);}
#include "guards.inc"
#undef GUARD
extern "C" void ppzero(uint8_t *rdram,recomp_context *ctx){
 uint32_t p=ctx->r4&0x1fffffff,len=ctx->r5;
 if(p>0x800000||len>0x800000-p)stop(77,p);
 for(unsigned i=0;i<len;i++)rdram[(p+i)^3]=0;
}
extern "C" recomp_func_t* get_function(int32_t addr){
 if(uint32_t(addr)==0x80103e40){
   if(!overlay)stop(78,addr);
   puts("OVERLAY 80103e40");
 }
#include "lookup.inc"
 stop(74,addr);
}
void run_thread_function(uint8_t* rdram,uint64_t addr,uint64_t sp,uint64_t arg){
 printf("THREAD %08x\n",unsigned(addr));
 recomp_context ctx{};ctx.r29=(int32_t)sp;ctx.r4=(int32_t)arg;ctx.f_odd=&ctx.f0.u32h;
 get_function((int32_t)addr)(rdram,&ctx);
}
extern "C" void __real_osEPiStartDma_recomp(uint8_t*,recomp_context*);
extern "C" void __wrap_osEPiStartDma_recomp(uint8_t* rdram,recomp_context* c){
 uint32_t req=c->r5&0x1fffffff;
 if(req>0x800000-sizeof(OSIoMesg))stop(79,c->r4);
 auto m=*(OSIoMesg*)(rdram+req);unsigned dest=m.dramAddr&0x1fffffff;unsigned src=m.devAddr&0x0fffffff;
 if(uint32_t(c->r4)==0x800336b8){
   unsigned off=m.devAddr;
   printf("SRAM %u %08x %08x %u\n",unsigned(c->r6),off,dest,m.size);
   if(c->r6>1||dest>=0x800000||m.size>0x800000-dest||off>=32768||m.size>32768-off||((OSPiHandle*)(rdram+0x336b8))->baseAddress!=0xa8000000u)stop(92,off);
   __real_osEPiStartDma_recomp(rdram,c);
   if(c->r2)stop(81,off);
   check_sram(rdram,dest,off,m.size);return;
 }
 if(uint32_t(c->r4)!=0x80800000||c->r6)stop(79,c->r4);
 auto rom=recomp::get_rom();
 if(dest>=0x800000||m.size>0x800000-dest||src>=rom.size()||m.size>rom.size()-src)stop(80,m.devAddr);
 printf("CART %08x %08x %u %08x\n",src,dest,m.size,m.hdr.retQueue);
 __real_osEPiStartDma_recomp(rdram,c);
 if(c->r2)stop(81,src);
 for(unsigned i=0;i<m.size;i++)if(rdram[(dest+i)^3]!=rom[src+i])stop(82,dest+i);
 load_bank(src,dest,m.size);
 if(++dma==1){
   if(src!=0x315b0||dest!=0x103e40||m.size!=484672)stop(83,dest);
   overlay=true;
 }
}
extern "C" void __real_osContInit_recomp(uint8_t*,recomp_context*);
extern "C" void __wrap_osContInit_recomp(uint8_t* rdram,recomp_context* c){
 __real_osContInit_recomp(rdram,c);
 unsigned mask=MEM_BU(0,c->r5);
 printf("MASK %u\n",mask);
 if(c->r2||mask!=unsigned(pad))stop(84,mask);
}
extern "C" unsigned do_sound_task(uint8_t*,const void*);
static bool process(uint8_t *rdram,const OSTask *task){
 if(task->t.type!=2)stop(85,task->t.type);
 do_sound_task(rdram,task);++audio;return true;
}
static void dump(const char* name,const void* bytes,size_t count){
 FILE* f=fopen(name,"wb");if(!f||fwrite(bytes,1,count,f)!=count||fclose(f))stop(86,count);
}
namespace vr=ultramodern::renderer;
extern "C" int render(uint8_t*,const void*);
struct Sink final:vr::RendererContext{
 Sink(){setup_result=vr::SetupResult::Success;chosen_api=vr::GraphicsApi::Auto;}
 bool valid()override{return true;}
 bool update_config(const vr::GraphicsConfig&,const vr::GraphicsConfig&)override{return false;}
 void enable_instant_present()override{}
 void send_dummy_workload(uint32_t)override{stop(87,0);}
 void update_screen()override{}
 void shutdown()override{}
 uint32_t get_display_framerate()const override{return 60;}
 float get_resolution_scale()const override{return 1;}
 void send_dl(const OSTask* t)override{
   unsigned p=t->t.data_ptr&0x1fffffff,n=t->t.data_size;
   printf("DISPLAY %u %08x %u AUDIO=%u DMA=%u\n",++frames,p,n,audio.load(),dma.load());
   if(!n||p>=0x800000||n>0x800000-p||t->t.type!=1)stop(88,p);
   bool record=true;
#ifdef WITH_GDI
   record=getenv("PP6_CAPTURE")!=nullptr;
#endif
   if(record && frames==1){dump("list.bin",ram+p,n);dump("task.bin",t,64);}
   if(render(ram,t))stop(90,p);
#if defined(WITH_VIEW) || defined(WITH_GDI)
   view_frame(ram,osViGetCurrentFramebuffer());
#endif
   char path[64];snprintf(path,sizeof(path),"render%03u.bin",frames.load());
   if(record && capture(frames.load()))dump(path,ram+0x38f800,320*240*2*3);
   if(frames==cutoff()){puts("DONE");std::_Exit(0);}
 }
};
static std::unique_ptr<vr::RendererContext> create(uint8_t*,vr::WindowHandle,bool){return std::make_unique<Sink>();}
namespace inp=ultramodern::input;
static inp::connected_device_info_t info(int i){return {i==0&&pad?inp::Device::Controller:inp::Device::None,inp::Pak::None};}
static bool input(int i,uint16_t *buttons,float*x,float*y){*buttons=i==0&&pad?(pad_at(frames.load())|held.load()):0;*x=i?0:float(axis_x.load());*y=i?0:float(axis_y.load());
 if(*buttons)printf("INPUT %u %04x\n",frames.load(),*buttons);
 return i==0&&pad;}
#ifdef WITH_GDI
int wmain(int argc,wchar_t **argv){
 setbuf(stdout,nullptr);setbuf(stderr,nullptr);
 std::vector<uint8_t> rom(0x1000000);
 if(!select_game(argc,argv,rom))return 65;
 pad=true;
 if(!getenv("PP6_END"))_putenv_s("PP6_END","10000");
 if(!getenv("PP6_HEADLESS"))_putenv_s("PP6_VIEW","1");
 puts("Arrows = D-pad | Enter = Start | Z = A | X = B | WASD = stick | Esc = quit");
#else
int main(int argc,char **argv){
 setbuf(stdout,nullptr);setbuf(stderr,nullptr);
 if(argc!=3)return 64;
 pad=argv[2][0]=='1';
 std::ifstream stream(argv[1],std::ios::binary);std::vector<uint8_t> rom(0x1000000);
 if(!stream.read((char*)rom.data(),rom.size())||stream.peek()!=EOF||memcmp(rom.data()+0x3b,"NP6J",4))return 65;
#endif
 reset_sram();
 recomp::set_rom_contents(std::move(rom));
 ram=(uint8_t*)calloc(1,0x1000000);
 if(!ram)return 66;
 recomp::do_rom_read(ram,(int32_t)0x80000400,0x10001000,0x100000);
 uint32_t* os=(uint32_t*)(ram+0x300);os[0]=1;os[2]=0xb0000000;os[3]=0;os[6]=0x800000;
 ultramodern::set_callbacks({nullptr,process},{create},{},{nullptr,input,nullptr,info},{},{},{},{});
 started=true;
 ultramodern::preinit(ram,{});
 recomp_context ctx{};ctx.f_odd=&ctx.f0.u32h;
 recomp_entrypoint(ram,&ctx);
 std::this_thread::sleep_for(std::chrono::seconds(90+cutoff()/10));stop(89,0);
}
extern "C" void do_break(uint32_t addr){stop(91,addr);}

// Only the bare-controller case is implemented. The trace returned 1 on all four ports.
extern "C" void pp_no_pak(uint8_t*,recomp_context* c){
 unsigned channel=c->r6;
 if(channel>=4||info(channel).connected_pak!=inp::Pak::None)stop(96,channel);
 printf("PAK %u NONE at %u\n",channel,frames.load());
 c->r2=1;
}
extern "C" void pp_pak_mask(uint8_t* rdram,recomp_context* c){
 if((c->r5&0x1fffffff)>=0x800000)stop(97,c->r5);
 for(int i=0;i<4;i++)if(info(i).connected_pak!=inp::Pak::None)stop(96,i);
 MEM_B(0,c->r5)=0;c->r2=0;
 printf("PAK_MASK 0 at %u\n",frames.load());
}
