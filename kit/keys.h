#pragma once
#include <stdlib.h>
#include <stdio.h>
// Space-free comma-separated triples start:length:hex-mask, indexed by graphics task.
static unsigned pad_at(unsigned n){
 const char *p=getenv("PP6_INPUT");
 unsigned mask=0;
 while(p&&*p){
  unsigned first,len,key;int used=0;
  if(sscanf(p,"%u:%u:%x%n",&first,&len,&key,&used)!=3 || key>65535 || used<=0)abort();
  if(n>=first && n-first<len)mask|=key;
  p+=used;if(*p==',')p++;else if(*p)abort();
 }
 return mask;
}
static unsigned cutoff(void){
 const char *p=getenv("PP6_END");
 unsigned n=p?(unsigned)atoi(p):420;
 if(!n||n>10000)abort();
 return n;
}
static int capture(unsigned frame){return frame==1||frame==32||frame==cutoff()||frame%30==0;}
