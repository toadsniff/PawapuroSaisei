set -eu
export ROOT="$PWD" inc="${PP6_INC:-/usr/include}"
python3 kit/record.py src/ref
cd src/ref/projects/unix
LOADLIBES="$ROOT/hle/sound.a $ROOT/video/driver.o $ROOT/video/graphics.a -lstdc++" source "$ROOT/kit/make.sh"
