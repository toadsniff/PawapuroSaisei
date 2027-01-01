#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "rsp.h"
#include "n64video.h"
static uint32_t sp[9],dp[8],vi[14],mi,dmem[2048];
#define imem (dmem+1024)
static uint32_t *dp_ptr[8],*vi_ptr[14];
static unsigned irq,submits;
static void notify(void){irq|=mi;}
static void submit(void){submits++;n64video_process_list();}
static void reject(void){fprintf(stderr,"Unexpected RSP callback\n");_Exit(165);}
#define logfun(name,fail) void name(const char* fmt,...){va_list ap;va_start(ap,fmt);vfprintf(stderr,fmt,ap);va_end(ap);fputs("\n",stderr);if(fail)_Exit(fail);}
logfun(msg_error,164)
logfun(msg_warning,0)
logfun(msg_debug,0)
static void setup(uint8_t *ram){
 RSP_INFO i={0};
 i.MemorySwapped=1;i.RDRAM=ram;i.DMEM=(uint8_t*)dmem;i.IMEM=(uint8_t*)imem;
 i.MI_INTR_REG=&mi;
 i.SP_MEM_ADDR_REG=&sp[0];i.SP_DRAM_ADDR_REG=&sp[1];i.SP_RD_LEN_REG=&sp[2];i.SP_WR_LEN_REG=&sp[3];
 i.SP_STATUS_REG=&sp[4];i.SP_DMA_FULL_REG=&sp[5];i.SP_DMA_BUSY_REG=&sp[6];i.SP_SEMAPHORE_REG=&sp[7];i.SP_PC_REG=&sp[8];
 i.DPC_START_REG=&dp[0];i.DPC_END_REG=&dp[1];i.DPC_CURRENT_REG=&dp[2];i.DPC_STATUS_REG=&dp[3];
 i.DPC_CLOCK_REG=&dp[4];i.DPC_BUFBUSY_REG=&dp[5];i.DPC_PIPEBUSY_REG=&dp[6];i.DPC_TMEM_REG=&dp[7];
 i.CheckInterrupts=&notify;i.ProcessDList=&reject;i.ProcessAList=&reject;i.ShowCFB=&reject;i.ProcessRdpList=&submit;
 InitiateRSP(i,NULL);
 struct n64video_config cfg;
 n64video_config_init(&cfg);
 for(int j=0;j<8;j++)dp_ptr[j]=dp+j;
 for(int j=0;j<14;j++)vi_ptr[j]=vi+j;
 cfg.gfx.rdram=ram;cfg.gfx.rdram_size=0x800000;cfg.gfx.dmem=i.DMEM;
 cfg.gfx.vi_reg=vi_ptr;cfg.gfx.dp_reg=dp_ptr;cfg.gfx.mi_intr_reg=&mi;cfg.gfx.mi_intr_cb=&notify;
 cfg.parallel=false;cfg.dp.compat=DP_COMPAT_HIGH;
 dp[3]=0x80;
 n64video_init(&cfg);
}
int render(uint8_t *ram,const void *task){
 static unsigned id;
 if(!id)setup(ram);
 mi=irq=submits=0;sp[4]=0x40;sp[8]=0;
 uint32_t *t=dmem+0x3f0;
 memcpy(t,task,64);
 unsigned fields[]={2,4,6,8,10,11,12,14};
 for(unsigned i=0;i<8;i++)t[fields[i]]&=0x1fffffff;
 if(t[0]!=1||t[3]>4096||t[2]>0x800000-t[3])return 1;
 memcpy(imem,ram+t[2],t[3]);
 for(int j=0;j<12;j++){DoRspCycles(0xffffffff);if(sp[4]&2)break;fprintf(stderr,"pause %x %x %x %x %x %x %x\n",sp[8],sp[4],dp[3],sp[0],sp[1],imem[32],dmem[0]);}
 printf("RDP %u packets=%u SP=%08x MI=%08x IRQ=%x\n",++id,submits,sp[4],mi,irq);
 if(!submits||(sp[4]&0x203)!=0x203||!(irq&0x20))return 2;
 return 0;
}
unsigned pp6_sp(void){return sp[4];}
unsigned pp6_mi(void){return mi;}
