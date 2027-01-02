// flags: o1
#include <vector>
#include <list>
#include <map>
#include <utility>
#include <deque>
#include <string.h>
#include <string>
#include "cRZString.h"

typedef unsigned int u32;
template class std::vector<cRZString>;
template class std::list<cRZString>;
template class std::vector<std::pair<cRZString, cRZString> >;
template class std::vector<std::pair<u32, cRZString> >;
template class std::vector<std::pair<u32, std::string> >;
template class std::list<std::pair<cRZString, cRZString> >;
template class std::deque<cRZString>;
template class std::map<cRZString, cRZString>;
template class std::map<u32, cRZString>;
template class std::map<cRZString, u32>;
template class std::vector<std::wstring>;
template class std::basic_string<unsigned short>;
template class std::vector<std::string>;
template class std::list<std::string>;
// @place 00916798 ??0?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@QAE@PBGIABV?$allocator@G@1@@Z
// @place 0091CB6D ??$__uninitialized_fill_n@PAU?$pair@VcRZString@@V1@@_STL@@IU12@@_STL@@YAPAU?$pair@VcRZString@@V1@@0@PAU10@IABU10@ABU__false_type@0@@Z
// @place 0091CB44 ??$__uninitialized_copy@PBU?$pair@VcRZString@@V1@@_STL@@PAU12@@_STL@@YAPAU?$pair@VcRZString@@V1@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// @place 0091CB44 ??$__uninitialized_copy@PAU?$pair@VcRZString@@V1@@_STL@@PAU12@@_STL@@YAPAU?$pair@VcRZString@@V1@@0@PAU10@00ABU__false_type@0@@Z
// @place 0091CDCA ??$__destroy_aux@PAU?$pair@VcRZString@@V1@@_STL@@@_STL@@YAXPAU?$pair@VcRZString@@V1@@0@0ABU__false_type@0@@Z
// @place 0091CDCA ??$__destroy@PAU?$pair@VcRZString@@V1@@_STL@@U12@@_STL@@YAXPAU?$pair@VcRZString@@V1@@0@00@Z
// @place 0091CDCA ??$_Destroy@PAU?$pair@VcRZString@@V1@@_STL@@@_STL@@YAXPAU?$pair@VcRZString@@V1@@0@0@Z
// @place 0091D075 ?_M_insert_overflow@?$vector@U?$pair@VcRZString@@V1@@_STL@@V?$allocator@U?$pair@VcRZString@@V1@@_STL@@@2@@_STL@@IAEXPAU?$pair@VcRZString@@V1@@2@ABU32@ABU__false_type@2@I_N@Z
// @place 0091D130 ?push_back@?$vector@U?$pair@VcRZString@@V1@@_STL@@V?$allocator@U?$pair@VcRZString@@V1@@_STL@@@2@@_STL@@QAEXABU?$pair@VcRZString@@V1@@2@@Z
// @place 0091CE50 ??1?$vector@U?$pair@VcRZString@@V1@@_STL@@V?$allocator@U?$pair@VcRZString@@V1@@_STL@@@2@@_STL@@QAE@XZ
