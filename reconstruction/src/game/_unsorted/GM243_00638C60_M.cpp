#include <vector>
#include "cRZRect.h"

typedef std::vector<cRZRect> tContainer;
template void tContainer::_M_insert_overflow(cRZRect *, const cRZRect &, const std::__false_type &, unsigned int, bool);
// @place 00638C60 ?_M_insert_overflow@?$vector@UcRZRect@@V?$allocator@UcRZRect@@@_STL@@@_STL@@IAEXPAUcRZRect@@ABU3@ABU__false_type@2@I_N@Z
