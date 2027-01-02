// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cGZWinOutline.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <vector>
#include "cIGZFontService.h"

// (a 4-byte element with out-of-line copy, assignment and destructor)
// A row of cGZWinOutline::scanlines, which is a list of uint32_t. These copies are named for int: symbols.txt has the names for uint32_t
// at other copies (erase 0x00891BAD, copy constructor 0x00916712) than the ones the program calls here (0x0093A22B, 0x0099D8F3).
typedef std::list<int> cItem;

template class std::vector<cItem>;
template void std::fill(cItem *, cItem *, const cItem &);
// @place 009CB959 ??4?$list@HV?$allocator@H@_STL@@@_STL@@QAEAAV01@ABV01@@Z
// @place 009CB9C1 ??$fill@PAV?$list@HV?$allocator@H@_STL@@@_STL@@V12@@_STL@@YAXPAV?$list@HV?$allocator@H@_STL@@@0@0ABV10@@Z
// @place 009CBA0D ??$__uninitialized_fill_n@PAV?$list@HV?$allocator@H@_STL@@@_STL@@IV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@IABV10@ABU__false_type@0@@Z
// @place 009CBA35 ??$__copy_backward@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@H@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009CBAAA ??$__copy_ptrs@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABU__false_type@0@@Z
// @place 009CBA81 ??$__uninitialized_copy@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABU__false_type@0@@Z
// @place 009CBAAA ??$__copy_backward_ptrs@PAV?$list@HV?$allocator@H@_STL@@@_STL@@PAV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@00ABU__false_type@0@@Z
// @place 009CBAC7 ??$uninitialized_fill_n@PAV?$list@HV?$allocator@H@_STL@@@_STL@@IV12@@_STL@@YAPAV?$list@HV?$allocator@H@_STL@@@0@PAV10@IABV10@@Z
// @place 009CBD26 ?_M_fill_insert@?$vector@V?$list@HV?$allocator@H@_STL@@@_STL@@V?$allocator@V?$list@HV?$allocator@H@_STL@@@_STL@@@2@@_STL@@QAEXPAV?$list@HV?$allocator@H@_STL@@@2@IABV32@@Z
