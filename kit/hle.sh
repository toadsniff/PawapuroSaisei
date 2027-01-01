set -eu
mkdir -p hle
(
cd hle
gcc -std=gnu11 -fPIC -O2 -fno-strict-aliasing -I../src/hle/src -c ../kit/task.c ../src/hle/src/{alist*,audio,cicx105,hle,hvqm,jpeg,memory,mp3,musyx,re2}.c
ar rcs sound.a *.o
)
