set -eu
python3 - <<'PY'
from pathlib import Path
p=Path("src/recomp/src/recompilation.cpp")
s=p.read_text()
old="return JalResolutionResult::NoMatch;"
assert s.count(old)==1
p.write_text(s.replace(old,"return JalResolutionResult::Ambiguous; // Route an unresolved external call to the checked runtime lookup."))
PY
cmake -G Ninja -S src/recomp -B cli -DCMAKE_BUILD_TYPE=Release '-DCMAKE_CXX_FLAGS_RELEASE=-O1 -DNDEBUG'
cmake --build cli --target N64RecompCLI -j5
