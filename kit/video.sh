set -eu
mkdir -p video
cd video
rsp="../src/mupen64plus-rsp-cxd4"
rdp="../src/angrylion-rdp-plus/src/core"
python3 - "$rsp" <<'PY'
from pathlib import Path
import sys
s=(Path(sys.argv[1])/'module.c').read_text()
a=s.index('#ifndef _WIN32',s.index('signal(SIGILL, ISA_op_illegal);'))
b=s.index('    if (su_max_address',a)
s=s[:a]+'    su_max_address = 0x7fffff;\n'+s[b:]
s=s.replace('    update_conf(CFG_FILE);','    memset(conf, 0, 32);')
Path('module.c').write_text(s)
PY
gcc -fPIC -O2 -fwrapv -fno-strict-aliasing -I"$rsp" -I../src/ref/src/api -masm=intel -DPLUGIN_API_VERSION=0x0101 -DARCH_MIN_SSE2 -msse2 -mstackrealign -c module.c "$rsp"/su.c "$rsp"/vu/{vu,multiply,add,select,logical,divide}.c
gcc -fPIC -O2 -fwrapv -fno-strict-aliasing -I"$rdp" -c "$rdp"/n64video.c
g++ -fPIC -std=c++17 -O2 -c "$rdp"/parallel.cpp
ar rcs graphics.a *.o
cd ..
gcc -c -fPIC -O2 -DPLUGIN_API_VERSION=0x0101 -DARCH_MIN_SSE2 -Isrc/mupen64plus-rsp-cxd4 -Isrc/angrylion-rdp-plus/src/core kit/video.c -o video/driver.o
