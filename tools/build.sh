#!/bin/sh
# Build in the container and compare the result with the reference image.
# (The XP-VM original of this script is preserved in tools/vm/.)
D=$(cd "$(dirname "$0")/.." && pwd)
R=$D/buildroot   # the build tree: the only folder mounted in the container
bat='C:\SimCity4\SC4000Projects\Ep1\build.bat'
exe="$R/SC4000Projects/Ep1/out/ReleaseSRT/SimCity 4.exe"
V=$D/venv/Scripts/python.exe
rm -f "$exe"     # (a failed build left the last good exe here, and it compared IDENTICAL)
# (after a git pull the generated scaffold belongs to the old lists, and the program would only come out different)
if [ ! -d "$D/reconstruction/scaffold/text" ] || [ "$D/reconstruction/decompiled.txt" -nt "$D/reconstruction/scaffold/text" ] ||
   [ "$D/reconstruction/place/libs/ranges.txt" -nt "$D/reconstruction/scaffold/text" ]; then
  rm -f "$D/work/built.exe"
  echo "NO EXE (build refused: the scaffold is missing or older than decompiled.txt; ./sc4 setup makes it again)"
  exit 1
fi
# bring the build tree up to date and list what to compile, to place and to put into the libraries: build.bat needs these lists,
# and after a git pull the tree would otherwise build the old sources
if ! "$V" "$D/tools/sync.py"; then
  rm -f "$D/work/built.exe"
  echo "NO EXE (build refused: tools/sync.py failed)"
  exit 1
fi
# build.bat pastes vc6pp/vc70/icl first lines into commands: refuse bad ones before anything runs
# (built.exe goes first, so a refusal cannot leave the previous one to compare as identical)
if ! "$D/venv/Scripts/python.exe" "$D/tools/flagcheck.py" --tree "$D/reconstruction/src" "$R/SC4000Projects/Ep1/src"; then
  rm -f "$D/work/built.exe"
  echo "NO EXE (build refused)"
  exit 1
fi
# (old STLport objects would link and only show as differences)
if ! "$D/venv/Scripts/python.exe" "$D/tools/build_stlport.py" --state; then
  rm -f "$D/work/built.exe"
  echo "NO EXE (build refused)"
  exit 1
fi
"$D/tools/cbox.sh" run cmd /c "call $bat" 2>&1 | grep -v "^mksyms" | tail -40
rm -f "$D/work/built.exe"
exe="$R/SC4000Projects/Ep1/out/ReleaseSRT/SimCity 4.exe"
cp "$exe" "$D/work/built.exe" 2>/dev/null &&
  "$D/venv/Scripts/python.exe" "$D/tools/pecmp.py" "$D/work/reference.exe" "$D/work/built.exe" "$D/work/functions.tsv" 2>/dev/null | grep -v " 0 differing" ||
  echo "NO EXE (build failed)"
