set -eu
opts=()
if [[ "${PP6_SDL:-0}" = 1 ]];then
 if [[ -n "${PP6_INC:-}" ]];then opts+=(-DWITH_VIEW "-I$PP6_INC/SDL2" "-I$PP6_INC/x86_64-linux-gnu" -l:libSDL2-2.0.so.0)
 else read -ra flags <<<"$(pkg-config --cflags --libs sdl2)"; opts+=(-DWITH_VIEW "${flags[@]}");fi
fi
g++ -g1 -std=c++20 -O0 -ffunction-sections -fdata-sections -I../src/recomp/include -I../src/modern/librecomp/include -I../src/modern/ultramodern/include -I../src/modern/thirdparty -I../src/modern/thirdparty/concurrentqueue -I../kit -I. -Igenerated ../kit/host.cpp obj/*.o ../lib/*.o ../u/libultramodern.a ../hle/sound.a ../video/driver.o ../video/graphics.a -Wl,--gc-sections,--wrap=osEPiStartDma_recomp,--wrap=osContInit_recomp -pthread -lm "${opts[@]}" -o native
