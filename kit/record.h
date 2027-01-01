#include "device/rdram/rdram.h"
#include "plugin/plugin.h"
#include <stdio.h>
#include <stdlib.h>
uint8_t *pp6_memory;extern unsigned pp6_frame;
static void record(struct r4300_core *cpu){
 static unsigned n;static FILE *f;static unsigned seen[0x200000];
 if(!n){srand(1);pp6_memory=(uint8_t*)cpu->rdram->dram;}
 if(++n>3900000000u)exit(123);
 unsigned pc=*r4300_pc(cpu);
 if(pc==0x80000400u&&!f){
   f=fopen("calls","wb"); if(!f)exit(70);
   Controls[0].Present=1;
   for(int i=1;i<4;i++)Controls[i].Present=0;
 }
 if(!f)return;
 unsigned p=pc&0x1fffffff;
 if(p>=0x800000u)exit(78);
 unsigned w=cpu->rdram->dram[p>>2];
 int64_t *r=r4300_regs(cpu);
 if(pc==0x8001f500){unsigned *q=cpu->rdram->dram+((r[5]&0x7fffff)>>2);if(q[2]==0x801ed730u&&r[4]!=(int32_t)0x800336b8u)for(unsigned idx=0x1ed730/4;idx<0x300000/4;idx++)seen[idx]=0;printf("PI %u %08x %08x %08x %u\n",pp6_frame,(unsigned)r[4],q[3],q[2],q[4]);}
 if(!seen[p>>2]++ || (w>>26==0 && (w&63)==9)||pc==0x80019c90 ||pc==0x8001f500 || pc==0x80001c34 || pc==0x8001e73c){
    uint32_t row[]={pp6_frame,pc,w,r[31],r[4],r[5],r[6],r[7],r[(w>>21)&31],r[2]};
    fwrite(row,4,10,f);
 }
}
