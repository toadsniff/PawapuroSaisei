#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
rom=$(realpath "$1")
expected=a1bfce91126b3792567a1d1a66c40e08e7eabc3d0ccce2920253118d9ac0be8f
if [[ "$(sha256sum < "$rom" | cut -d' ' -f1)" != "$expected" ]];then echo "Unexpected image. Use Japanese game 6, revision 0." >&2;exit 65;fi
for tool in python3 curl tar cmake gcc g++ ninja ar;do command -v "$tool" >/dev/null || { echo "Install $tool in your Linux developer environment" >&2;exit 69; };done
build=$(mktemp -d "$HOME/pp6-XXXXXXXX")
echo "Private build files will remain in $build"
cp -R "$root/kit" "$build/"
cd "$build"
if [[ -z "${ZIG:-}" ]] && ! command -v zig >/dev/null;then
 python3 -m pip install --target "$build/tool" --disable-pip-version-check --no-deps 'ziglang==0.14.1'
 export ZIG=$build/tool/ziglang/zig
fi
bash kit/tools.sh
bash kit/build.sh "$rom"
python3 kit/run.py "$rom" intro
python3 kit/win.py
mkdir "$root/win"
cp win/PP6-Diagnostic.exe "$root/win/"
echo "Private test executable created in win."
