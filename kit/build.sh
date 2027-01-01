set -euo pipefail
rom=$(realpath "$1")
mkdir test
cd test
cp ../kit/targets.json .
python3 ../kit/gen.py "$rom"
../cli/N64Recomp input.toml
bash ../kit/cgen.sh
bash ../kit/link.sh
