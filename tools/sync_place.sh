#!/bin/sh
# Re-run the combined library placement (tools/place.py), regenerate the scaffold and the
# derived name lists, and copy what changed to the build tree.
# The objects are the ones the last build used (obj/libsrc, buildroot/ThirdParty), sorted into
# work/placeobj/<library>: ranges.txt names each section's library by that folder.
D=$(cd "$(dirname "$0")/.." && pwd)
P="$D/venv/Scripts/python.exe"
L="$D/buildroot/SC4000Projects/Ep1/out/ReleaseSRT/obj/libsrc"
T="$D/buildroot/ThirdParty"
O="$D/work/placeobj"
for f in "$L/lua.done" "$L/libcmt.done" "$L/scion.done" "$L/icl5.done" "$T/stlport453" "$T/stlport453_vc70"; do
  [ -e "$f" ] || { echo "sync_place: $f is missing: run ./sc4 setup and tools/build.sh once"; exit 1; }
done
take() {   # take <library> <source files>: the objects compiled from them
  mkdir -p "$O/$1" && lib=$1 && shift
  for s in "$@"; do b=$(basename "$s"); echo "$L/${b%.*}.obj"; done | xargs cp -t "$O/$lib"
}
rm -rf "$O"
# (the Lua sources include some build.bat does not compile)
take lua $(for s in "$T"/lua-5.0/src/*.c "$T"/lua-5.0/src/lib/*.c; do [ -e "$L/$(basename "$s" .c).obj" ] && echo "$s"; done) &&
take libcmt "$L"/m[0-9]*_*.obj &&
take scion_o1 "$T"/scion/framework/src/*.cpp "$T"/scion/gzresource/src/*.cpp && rm -f "$O/scion_o1/cRZString.obj" &&
take z $(for s in "$T"/zlib-1.1.3/*.c; do [ -e "$L/$(basename "$s" .c).obj" ] && echo "$s"; done) &&
take j6a "$L"/j*.obj && take pa_um "$L"/png*.obj &&
take ircmt cpcheck_mt cpu_disp_mt dispfail_mt pgopti_mt psa_mt vecmem xmm_malloc_mt || exit 1
rm -rf "$D/work/place_libs"
"$P" "$D/tools/place.py" "$D/work/reference.exe" "$D/work/place_libs" libs "$O/lua" "$O/libcmt" "$T/stlport453" "$O/scion_o1" "$O/z" "$O/j6a" "$O/pa_um" "$O/ircmt" -x "$D/reconstruction/place/exclude.txt" -P "$D/reconstruction/place/hints.txt" \
  -own "$T/stlport453_vc70" 9DC720 9EEB70 -rec "$D/reconstruction" -f "$D/work/functions_all.tsv" 2>&1 | grep -v "platform independent" | tail -3
[ -e "$D/work/place_libs/report.txt" ] || { echo "sync_place: tools/place.py failed; nothing changed"; exit 1; }
rm -rf "$D/reconstruction/place/libs" && mkdir -p "$D/reconstruction/place/libs"
cp "$D/work/place_libs"/*.map "$D/work/place_libs"/defined.txt "$D/work/place_libs"/externs.txt "$D/work/place_libs"/ranges.txt "$D/work/place_libs"/report.txt "$D/reconstruction/place/libs/"
sed 's/$/\r/' "$D/work/place_libs/includes.txt" > "$D/reconstruction/place/libs/includes.txt"
rm -rf "$D/reconstruction/scaffold/text"
"$P" "$D/tools/gen_scaffold.py" "$D/work/reference.exe" "$D/work/functions_all.tsv" "$D/reconstruction/scaffold" "$D/reconstruction/decompiled.txt" "$D/reconstruction/place/libs/ranges.txt" 2>&1 | grep -v "platform independent" | tail -3
# (drops and aliases read the new placement, so they come after it)
"$D/tools/mkdrops.sh"
"$P" "$D/tools/mkalias.py" "$D/reconstruction" >/dev/null 2>&1
"$P" "$D/tools/mkincludes.py" "$D/reconstruction" >/dev/null 2>&1
"$P" "$D/tools/sync.py" 2>&1 | grep -v "platform independent"
