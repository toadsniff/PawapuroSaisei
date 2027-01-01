set -euo pipefail
mkdir -p obj
printf '%s\n' generated/funcs_*.c | xargs -P 6 -n 1 bash -c 'gcc -O0 -std=gnu11 -fno-strict-aliasing -fwrapv -I../src/recomp/include -I../kit -I. -Igenerated -c "$0" -o "obj/$(basename "$0" .c).o"'
