// (default /O2 flags) STLport vector instances of the span helpers (0x932070 area)
#include <vector>
#include <algorithm>
typedef short int16_t;
typedef int int32_t;
// one horizontal run of a filled shape (as in Gfx930.cpp): the row, then its left and right end
typedef std::pair<int16_t, int16_t> cSpanRange;
typedef std::pair<int32_t, cSpanRange> cSpan;
template class std::vector<cSpan>;
// @place 009320D0 ?reserve@?$vector@U?$pair@HU?$pair@FF@_STL@@@_STL@@V?$allocator@U?$pair@HU?$pair@FF@_STL@@@_STL@@@2@@_STL@@QAEXI@Z
