from pathlib import Path
import sys
p=Path(sys.argv[1])/'src'
def edit(file,old,new):
 q=p/file;s=q.read_text();assert s.count(old)==1,(file,old);q.write_text(s.replace(old,new))
keys=Path(__file__).with_name('keys.h').read_text().replace('#pragma once','')
cpu='device/r4300/pure_interp.c'
sp='device/rcp/rsp/rsp_core.c'
edit(cpu,'void run_pure_interpreter(',Path(__file__).with_name('record.h').read_text()+'\nvoid run_pure_interpreter(')
edit(cpu,'     InterpretOpcode(r4300);\n','     record(r4300); InterpretOpcode(r4300);\n')
edit('plugin/dummy_input.c','    ControlInfo.Controls[0].Present = 1;', '''    ControlInfo.Controls[0].Present = 1;
    ControlInfo.Controls[0].Plugin = PLUGIN_NONE;''')
edit('plugin/dummy_input.c','void dummyinput_GetKeys(',keys+'\nextern unsigned pp6_frame;\nvoid dummyinput_GetKeys(')
edit('plugin/dummy_input.c','    Keys->Value = 0x0000;', '''    unsigned mask=Control?0:pad_at(pp6_frame);
    Keys->Value = ((mask>>8)&255)|((mask&255)<<8);
    if(mask)printf("INPUT %u %04x\\n",pp6_frame,mask);''')
edit(sp,'void do_SP_Task(struct rsp_core* sp)\n{',keys+'''
unsigned pp6_frame;
void do_SP_Task(struct rsp_core* sp)
{
    extern uint8_t *pp6_memory;
    extern int render(uint8_t*,const void*);
    extern unsigned pp6_sp(void),pp6_mi(void);
    extern unsigned do_sound_task(uint8_t*,const void*);
    if(sp->mem[0x3f0]!=2 && sp->mem[0x3f0]!=1)exit(115);
''')
a=(p/sp).read_text()
i=a.index('rsp.doRspCycles(0xffffffff);',a.index('//audio.processAList'))
a=a[:i]+'''sp->regs[SP_STATUS_REG]=do_sound_task(pp6_memory,sp->mem+0x3f0);
        sp->mi->regs[MI_INTR_REG] |= MI_INTR_SP;'''+a[i+len('rsp.doRspCycles(0xffffffff);'):]
a=a.replace('rsp.doRspCycles(0xffffffff);','''if(render(pp6_memory,sp->mem+0x3f0))exit(117);
        sp->regs[SP_STATUS_REG]=pp6_sp();
        sp->mi->regs[MI_INTR_REG] |= pp6_mi();
        ++pp6_frame;
        if(capture(pp6_frame)){
          char name[64];snprintf(name,sizeof(name),"render%03u.bin",pp6_frame);
          FILE *f=fopen(name,"wb");if(!f||fwrite(pp6_memory+0x38f800,1,460800,f)!=460800||fclose(f))exit(118);
          fflush(stdout);
        }
        if(pp6_frame==cutoff())exit(0);''',1)
(p/sp).write_text(a)
edit('main/main.c','            l_paks_idx[i] = 0;', '''            l_paks_idx[i] = 0;
            Controls[i].Plugin = PLUGIN_NONE;
            cin_compats[i].last_pak_type = PLUGIN_NONE;''')
