"""Private, process-isolated reference capture. Run via the driver only."""
import ctypes as C, pathlib,sys,hashlib,os
P=pathlib.Path
lib,dat,rom=sys.argv[1:]
buf=P(rom).read_bytes()
if hashlib.sha256(buf).hexdigest()!='a1bfce91126b3792567a1d1a66c40e08e7eabc3d0ccce2920253118d9ac0be8f':raise ValueError('Wrong ROM')
os.environ.update(SDL_VIDEODRIVER='dummy',SDL_AUDIODRIVER='dummy',HOME=str(P.cwd()),XDG_DATA_HOME=str(P.cwd()),XDG_CONFIG_HOME=str(P.cwd()))
core=C.CDLL(lib)
def ok(x):
    if x:raise RuntimeError('Mupen API error '+str(x))
@C.CFUNCTYPE(None,C.c_void_p,C.c_int,C.c_char_p)
def log(_,level,msg):
    if level<=1:print(msg.decode(errors='replace'),flush=True)
ok(core.CoreStartup(0x020001,os.fsencode(P.cwd()),os.fsencode(dat),None,log,None,None))
s=C.c_void_p()
ok(core.ConfigOpenSection(b'Core',C.byref(s)))
ok(core.ConfigSetParameter(s,b'R4300Emulator',1,C.byref(C.c_int(0))))
hold=C.create_string_buffer(buf)
ok(core.CoreDoCommand(1,len(buf),hold))
ok(core.CoreDoCommand(5,0,None))
raise RuntimeError('Emulator returned before trace stop')
