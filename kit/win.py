"""Cross-link a private developer build from this kit. Run from the build root after kit/build.sh."""
import shutil,os,sys,subprocess,concurrent.futures,hashlib,shlex
from pathlib import Path as P
out=P('win');out.mkdir(exist_ok=True)
zig=os.getenv('ZIG','zig')
if subprocess.check_output([zig,'version']).strip()!=b'0.14.1':raise SystemExit("Use Zig 0.14.1")
os.environ.setdefault('ZIG_GLOBAL_CACHE_DIR',str(out.resolve()/'global'))
os.environ.setdefault('ZIG_LOCAL_CACHE_DIR',str(out.resolve()/'cache'))
def put(p,body):
 if not p.exists() or p.read_text()!=body:p.write_text(body)
put(out/'Windows.h','#include <windows.h>\n')
src=P('video/module.c').read_text()
i=src.index('#ifdef WIN32',src.index('NOINLINE void message(const char* body)\n{'))
j=src.index('#endif',i)
put(out/'module.c',src[:i]+'    fprintf(stderr,"%s\\n",body);exit(165);\n'+src[j+6:])
rsp='src/mupen64plus-rsp-cxd4';rdp='src/angrylion-rdp-plus/src/core'
ultra='src/modern/ultramodern';lib='src/modern/librecomp';tp='src/modern/thirdparty'
todo=[]
def add(file,opts):
 p=P(file);dest=out/(p.stem+'_'+p.suffix[1:]+'.obj')
 if any(t[1]==dest for t in todo):raise RuntimeError('object collision '+str(p))
 cmd=[zig,'cc' if p.suffix=='.c' else 'c++','-target','x86_64-windows-gnu','-O2' if p.suffix=='.c' and not p.name.startswith('funcs_') else '-O0','-g0','-ffile-prefix-map='+str(P(shutil.which(zig)).resolve().parent)+'=zig','-ffile-prefix-map='+str(P.cwd())+'=build','-ffunction-sections','-fdata-sections','-fno-strict-aliasing','-fwrapv','-DNOMINMAX','-Iwin',*shlex.split(opts),'-c',str(p),'-o',str(dest)]
 todo.append((p,dest,cmd))
common=f'-Isrc/recomp/include -I{ultra}/include -I{tp} -I{tp}/concurrentqueue -I{tp}/sse2neon -I{lib}/include -I{lib}/include/librecomp -Ikit -Itest -Itest/generated'
cpp='-std=c++20 '+common
for p in sorted(P(ultra+'/src').glob('*.cpp')):add(p,cpp)
for n in ['ultra_translation','cont','vi','sp','dp','ai']:
 add(lib+'/src/'+n+'.cpp',cpp+(' -DosContInit_recomp=__real_osContInit_recomp' if n=='cont' else ''))
# Keep the device path and in-memory SRAM. The Windows linker retains unused
# functions, so omit the file worker and its dependency on the outer save manager.
pi=P(lib+'/src/pi.cpp').read_text()
pi=pi[:pi.index('const std::u8string save_folder')] + pi[pi.index('void save_write_ptr'):pi.index('void read_save_file()')] + pi[pi.index('void do_dma('):]
put(out/'volatile.cpp',P('kit/volatile.cpp').read_text().replace('#include "../src/modern/librecomp/src/pi.cpp"',pi))
add(out/'volatile.cpp',cpp+' -Isrc/modern/librecomp/src -DosEPiStartDma_recomp=__real_osEPiStartDma_recomp')
for p in [out/'module.c',rsp+'/su.c']+[rsp+'/vu/'+n+'.c' for n in ['vu','multiply','add','select','logical','divide']]:
 add(p,f'-std=gnu11 -I{rsp} -Isrc/ref/src/api -DPLUGIN_API_VERSION=0x0101 -DARCH_MIN_SSE2 -msse2 -masm=intel')
add('kit/video.c',f'-std=gnu11 -DPLUGIN_API_VERSION=0x0101 -DARCH_MIN_SSE2 -I{rsp} -I{rdp}')
add(rdp+'/n64video.c',f'-std=gnu11 -I{rdp}')
add(rdp+'/parallel.cpp','-std=c++17')
for p in ['kit/task.c']+sorted(P('src/hle/src').glob('alist*.c'))+['src/hle/src/'+n+'.c' for n in ['audio','cicx105','hle','hvqm','jpeg','memory','mp3','musyx','re2']]:
 add(p,'-std=gnu11 -Isrc/hle/src')
for p in sorted(P('test/generated').glob('funcs_*.c')):add(p,'-std=gnu11 '+common)
add('kit/host.cpp',cpp+' -D__wrap_osEPiStartDma_recomp=osEPiStartDma_recomp -D__wrap_osContInit_recomp=osContInit_recomp -DWITH_GDI')
def compile_one(t):
 p,dest,cmd=t
 if not p.exists():raise FileNotFoundError(p)
 stamp=dest.with_suffix('.hash')
 digest=hashlib.sha256(P('test/targets.json').read_bytes()+P('kit/gen.py').read_bytes()+p.read_bytes()+str(cmd).encode()+b''.join(f.read_bytes() for f in sorted(P('kit').glob('*.h*')) if f.is_file() and (p.name=='host.cpp' or f.name!='gdi.hpp'))).hexdigest()
 if dest.exists() and stamp.exists() and stamp.read_text()==digest:return True
 with dest.with_suffix('.log').open('wb') as log:
  r=subprocess.run(cmd,stdout=log,stderr=log)
 if r.returncode:
  print('FAILED',p,flush=True);return False
 stamp.write_text(digest);return True
with concurrent.futures.ThreadPoolExecutor(5) as pool:
 ok=list(pool.map(compile_one,todo))
if not all(ok):sys.exit(1)
subprocess.run([zig,'c++','-target','x86_64-windows-gnu','-Wl,--gc-sections','-s',*[str(x[1]) for x in todo],'-municode','-lgdi32','-luser32','-lcomdlg32','-lbcrypt','-o',str(out/'PP6-Diagnostic.exe')],check=True)
