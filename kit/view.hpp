#pragma once
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
static std::atomic<unsigned> held{0};
static std::atomic<int> axis_x{0},axis_y{0};
#ifdef WITH_VIEW
#include <SDL.h>
[[noreturn]] static void view_fail(){
 fprintf(stderr,"SDL: %s\n",SDL_GetError());std::_Exit(105);
}
static void view_frame(uint8_t *ram,unsigned vi){
 if(!getenv("PP6_VIEW"))return;
 static SDL_Window *window;
 static SDL_Renderer *renderer;
 static SDL_Texture *texture;
 static uint32_t rgb[320*240];
 if(!window){
  if(SDL_Init(SDL_INIT_VIDEO))view_fail();
  window=SDL_CreateWindow("PawapuroSaisei 6   |   Development preview",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,960,720,SDL_WINDOW_RESIZABLE);
  if(!window) view_fail();
  renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
  if(!renderer || SDL_RenderSetLogicalSize(renderer,320,240))view_fail();
  texture=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,320,240);
  if(!texture)view_fail();
  printf("VIEW %s\n",SDL_GetCurrentVideoDriver());
 }
 SDL_Event event;
 while(SDL_PollEvent(&event)){
  if(event.type==SDL_QUIT||(event.type==SDL_KEYDOWN && event.key.keysym.scancode==SDL_SCANCODE_ESCAPE)){
   puts("CLOSED");std::_Exit(0);
  }
 }
 auto key=SDL_GetKeyboardState(nullptr);
 held=(key[SDL_SCANCODE_Z]<<15)|(key[SDL_SCANCODE_X]<<14)|(key[SDL_SCANCODE_C]<<13)|
      (key[SDL_SCANCODE_RETURN]<<12)|(key[SDL_SCANCODE_UP]<<11)|(key[SDL_SCANCODE_DOWN]<<10)|
      (key[SDL_SCANCODE_LEFT]<<9)|(key[SDL_SCANCODE_RIGHT]<<8)|(key[SDL_SCANCODE_Q]<<5)|(key[SDL_SCANCODE_E]<<4)|
      (key[SDL_SCANCODE_I]<<3)|(key[SDL_SCANCODE_K]<<2)|(key[SDL_SCANCODE_J]<<1)|key[SDL_SCANCODE_L];
 axis_x=key[SDL_SCANCODE_D]-key[SDL_SCANCODE_A];
 axis_y=key[SDL_SCANCODE_W]-key[SDL_SCANCODE_S];
 unsigned addr=vi&0x1fffffffu;
 if(addr!=0x38f800 && addr!=0x3b5000 && addr!=0x3da800)return;
 const auto src=reinterpret_cast<const uint16_t*>(ram+addr);
 for(unsigned i=0;i<320*240;i++){
  unsigned c=src[i^1];
  rgb[i]=0xff000000u|(((c>>11)*255/31)<<16)|((((c>>6)&31)*255/31)<<8)|(((c>>1)&31)*255/31);
 }
 if(SDL_UpdateTexture(texture,nullptr,rgb,320*4)||SDL_RenderClear(renderer)||SDL_RenderCopy(renderer,texture,nullptr,nullptr))view_fail();
 SDL_RenderPresent(renderer);
 static bool first=true;if(first){printf("PRESENT %08x\n",addr);first=false;}
}
#endif
