set -eu
python3 kit/fetch.py
bash kit/translator.sh
cmake -G Ninja -S src/modern/ultramodern -B u -DCMAKE_BUILD_TYPE=Release '-DCMAKE_CXX_FLAGS_RELEASE=-O1 -ffunction-sections -fdata-sections'
cmake --build u -j4
bash kit/lib.sh
bash kit/hle.sh
bash kit/video.sh
