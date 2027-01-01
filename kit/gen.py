from pathlib import Path as P
import struct,sys,json,hashlib,collections
rom=P(sys.argv[1]).resolve()
b=rom.read_bytes()
assert hashlib.sha256(b).hexdigest()=='a1bfce91126b3792567a1d1a66c40e08e7eabc3d0ccce2920253118d9ac0be8f'
maps={
0x19d60:'osInitialize',0x19c90:'osCreateThread',0x1a300:'osStartThread',0x1f1a0:'osCreatePiManager',0x1a230:'osSetThreadPri',0x1f5f0:'osCartRomInit',
0x19c60:'osCreateMesgQueue',0x1a0a0:'osSendMesg',0x19f70:'osRecvMesg',0x1a1d0:'osSetEventMesg',0x1bc80:'osCreateViManager',0x1c010:'osViSetMode',0x1c560:'osViBlack',0x1bfb0:'osViSetEvent',0x1c060:'osViSetSpecialFeatures',0x1a460:'osVirtualToPhysical',
0x1c8a0:'osContInit',0x1c6c0:'osContStartReadData',0x1c748:'osContGetReadData',0x1f500:'osEPiStartDma',
0x1b950:'osSpTaskLoad',0x1bb5c:'osSpTaskStartGo',0x1b780:'osAiSetFrequency',0x1b770:'osAiGetLength',0x1b8b0:'osAiSetNextBuffer',0x1bc00:'osViGetCurrentFramebuffer',0x1bc40:'osViGetNextFramebuffer',
0x25190:'osGetCount',0x25440:'osGetTime',0x19bb0:'osWritebackDCache',0x199e0:'osInvalDCache',0x19a90:'osInvalICache',0x19c30:'osWritebackDCacheAll',
0x19b10:'osSetIntMask',0x24f50:'__osDisableInt',0x24fc0:'__osRestoreInt',0x1fea0:'ppzero',0x1e330:'pp_no_pak',0x1de40:'pp_pak_mask'
}
maps.update({0x1c220:'osViSwapBuffer',0x1bb90:'osSpTaskYield',0x1bbb0:'osSpTaskYielded'})
bank=0x1ed730
banks={'title':(0x250500,0xc920),'menu':(0x2358c0,0x1ac40),'game':(0x18a880,0x8f9e0)}
sections=[(0x400,0x27850,0x1000,'main'),(0x103e40,0x17a380,0x315b0,'overlay')]
sections.extend((bank,bank+size,off,key) for key,(off,size) in banks.items())
def offset(p):
 for start,stop,off,label in sections:
  if start<=p<stop and (p<bank or label==current):return off+p-start
 raise ValueError((hex(p),current))
def word(p):return struct.unpack_from('>I',b,offset(p))[0]
groups={'base':{0x400,0xc50,0x2c88,0x170c,0x2488,0xfb0,0x7b8,0x3ee8,0x40f4,0xd9a4,0x15b950,0x142ff0,0x1510ac,0x151adc,0x151b34},**{k:set() for k in banks}}
if len(sys.argv)>2:
 for root in sys.argv[2:]:
  path=P(root)
  transfers={}
  for line in (path/'stdout.log').read_text().splitlines():
   if line.startswith('PI '):
    _,n,handle,off,addr,size=line.split()
    if int(addr,16)==0x80000000+bank and handle!='800336b8':
     transfers[int(n)]=next(k for k,(romoff,z) in banks.items() if romoff==int(off,16))
  current=None
  last=-1
  for n,p,w,ra,a,b0,c,d,rs,rv in struct.iter_unpack('<10I',(path/'calls').read_bytes()):
   if last!=n:
    for i in range(last+1,n+1):current=transfers.get(i,current)
    last=n
   p&=0x1fffffff
   if p<0x400:continue
   assert word(p)==w,(n,hex(p),current)
   target=None
   if w>>26==3:target=(w*4)&0xfffffff
   if w>>26==0 and w&63==9:target=rs&0x1fffffff
   if p==0x19c90 and c<0x80019000:target=c&0x1fffffff
   if target is not None:groups[current if target>=bank else 'base'].add(target)
 targets=groups['base']
 targets={p for p in targets if p not in range(0x19d60,0x19f70) and not (0x1bc80<=p<0x1c010 or 0x1c8a0<=p<0x1f500 or 0x1f5f0<=p<0x1fea0 or 0x24480<=p<0x25aa0 or 0x26b40<=p<0x27850)}
 targets-={0x1f330,0x1c5c0,0x1c650,0x1c7e4,0x1c270,0x1fb80}
 targets-=maps.keys()
 groups['base']=targets
 P('targets.json').write_text(json.dumps({k:sorted(v) for k,v in groups.items()},indent=1))
else:groups={k:set(v) for k,v in json.loads(P('targets.json').read_text()).items()}
def branch(p,w):return p+4+4*((w&65535)^32768)-4*32768
def walk(p):
 visited=set();pending=[p];calls=set()
 while pending:
  q=pending.pop()
  if q in visited:continue
  if q<p or (q!=p and (q in targets or q in maps)):
   calls.add(q);continue
  w=word(q);op=w>>26
  visited.add(q)
  if op==0 and w&63==8:
   visited.add(q+4);continue
  if op==2:
   visited.add(q+4);pending.append((w*4)&0xfffffff);continue
  if op==3 or op==0 and w&63==9:
   visited.add(q+4)
   if op==3:calls.add(w*4&0xfffffff)
   pending.append(q+8);continue
  if op in (1,4,5,6,7,20,21,22,23) or (op==17 and (w>>21)&31==8):
   visited.add(q+4);pending.append(branch(q,w))
   if w>>16!=0x1000:pending.append(q+8)
   continue
  pending.append(q+4)
 return max(visited)+4,calls
# Include reachable direct calls in the loaded game segments, keeping hardware entry points explicit.
for depth in range(4):
 extra={g:set() for g in groups}
 for current,own in groups.items():
  targets=groups['base']|own
  for p in sorted(own):
   end,calls=walk(p)
   for q in calls-targets:
    if q in maps:continue
    if 0x103e40<=q<0x17a380:
     extra['base'].add(q)
    elif current!='base' and bank<=q<bank+banks[current][1]:
     extra[current].add(q)
 for g,items in extra.items():groups[g].update(items)
 print('new targets',depth,sum(map(len,extra.values())))
functions={};guards={};needed=set()
for current,own in groups.items():
 targets=groups['base']|own
 for p in sorted(own):
  end,calls=walk(p)
  name='fn_%s_%08x'%(current,0x80000000+p)
  if end-p>0x1200:print('long',name,hex(end-p))
  functions[current,p]=(name,end-p)
  for q in calls:
   if q<bank:needed.add(('base',q))
   elif current!='base':needed.add((current,q))
for key,p in sorted(needed):
 if (key,p) in functions or p in maps:continue
 if any(start<=p<stop and (p<bank or key==label) for start,stop,off,label in sections):
  guards[key,p]='miss_%s_%08x'%(key,p+0x80000000)
print('targets',len(functions),'guards',len(guards),'groups',[(k,len(v)) for k,v in groups.items()])
ignore=list(guards.values())+['ppzero','pp_no_pak','pp_pak_mask']
cfg='''[input]
entrypoint=0x80000400
symbols_file_path="symbols.toml"
output_func_path="generated"
functions_per_output_file=48
recomp_include='#include "bridge.h"'
rom_file_path='''+json.dumps(str(rom))+'\n[patches]\nignored='+json.dumps(ignore)+'\n'
symbols=''
for start,stop,off,label in sections:
 group='base' if start<bank else label
 names={p:value for (k,p),value in functions.items() if k==group}
 if group=='base':names.update({p:(v,4) for p,v in maps.items()})
 names.update({p:(v,4) for (k,p),v in guards.items() if k==group})
 symbols+='[[section]]\nname=".%s"\nrom=0x%x\nvram=0x%x\nsize=0x%x\nfunctions=[\n'%(label,off,start+0x80000000,stop-start)
 for p,(name,size) in sorted(names.items()):
  if start<=p<stop:
   assert p+size<=stop
   symbols+='{name="%s",vram=0x%x,size=0x%x},\n'%(name,p+0x80000000,size)
 symbols+=']\n'
P('symbols.toml').write_text(symbols)
P('input.toml').write_text(cfg)
look=''
for k in groups:
 if k!='base':look+='if (active==0x%xu) '%banks[k][0]
 look+='switch(uint32_t(addr)){\n'
 for (g,p),(name,_) in functions.items():
  if k==g and p!=0x400:look+='case 0x%08xu:return %s;\n'%(p+0x80000000,name)
 look+='}\n'
P('lookup.inc').write_text(look)
P('banks.inc').write_text(''.join('BANK(0x%xu,0x%xu)\n'%v for v in banks.values()))
P('guards.inc').write_text(''.join('GUARD(%s, 0x%08xu)\n'%(name,p+0x80000000) for (k,p),name in guards.items()))
