#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "hle.h"
#include "hle_external.h"
#define diag(name,code) void name(void *context,const char *format,...){va_list ap;va_start(ap,format);vfprintf(stderr,format,ap);va_end(ap);fputs("\n",stderr);if(code)exit(code);}
diag(HleVerboseMessage,0)
diag(HleInfoMessage,0)
diag(HleWarnMessage,121)
diag(HleErrorMessage,122)
void HleCheckInterrupts(void *c){*(int*)c=1;}
void HleProcessDlistList(void *c){exit(123);}
void HleProcessAlistList(void *c){exit(124);}
void HleProcessRdpList(void *c){exit(125);}
void HleShowCFB(void *c){exit(126);}
int HleForwardTask(void *c){exit(127);}
unsigned do_sound_task(uint8_t* ram, const void* data){
 static struct hle_t h;static uint32_t scratch[2048],regs[18];
 static int interrupt;
 if(!h.dram)hle_init(&h,ram,(uint8_t*)scratch,(uint8_t*)scratch+4096,
 regs,regs+1,regs+2,regs+3,regs+4,regs+5,regs+6,regs+7,regs+8,regs+9,
 regs+10,regs+11,regs+12,regs+13,regs+14,regs+15,regs+16,regs+17,&interrupt);
 memcpy(scratch+0x3f0,data,64);
 if(scratch[0x3f0]!=2)exit(128);
 unsigned fields[]={2,4,6,8,10,11,12,14};
 for(int i=0;i<8;i++)scratch[0x3f0+fields[i]]&=0x1fffffff;
 regs[0]=0;regs[5]=0x40;interrupt=0;
 hle_execute(&h);
 if((regs[5]&0x203)!=0x203||!(regs[0]&1)||!interrupt)exit(129);
 return regs[5];
}
