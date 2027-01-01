set -e
cd src/modern
mkdir -p ../../lib
for name in ultra_translation cont vi sp dp ai;do
 g++ -c -std=c++20 -g0 -O1 -ffunction-sections -fdata-sections -I../recomp/include -Ilibrecomp/include -Ilibrecomp/include/librecomp -Iultramodern/include -Ithirdparty -Ithirdparty/concurrentqueue -Ithirdparty/sse2neon librecomp/src/$name.cpp -o ../../lib/$name.o
done
g++ -c -std=c++20 -g0 -O1 -ffunction-sections -fdata-sections -I../recomp/include -Ilibrecomp/include -Ilibrecomp/include/librecomp -Iultramodern/include -Ithirdparty -Ithirdparty/concurrentqueue -Ithirdparty/sse2neon ../../kit/volatile.cpp -o ../../lib/pi.o
