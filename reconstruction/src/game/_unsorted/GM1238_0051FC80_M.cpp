// @place 0051FC80 ?clear@?$hashtable@U?$pair@$$CBHUtNames_0051FC80@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUtNames_0051FC80@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUtNames_0051FC80@@@_STL@@@2@@_STL@@QAEXXZ
// STLport's hashtable<>::clear(), instantiated from the library headers. The value has three cRZString members.
#include <hash_map>
#include <string>
#include "cRZString.h"

struct tNames_0051FC80   // 0x3c bytes
{
	cRZString first, second, third;
};

typedef std::pair<const int, tNames_0051FC80> tPair_0051FC80;
typedef std::hashtable<tPair_0051FC80, int, std::hash<int>, std::_Select1st<tPair_0051FC80>, std::equal_to<int>, std::allocator<tPair_0051FC80> > tHashTable_0051FC80;

template void tHashTable_0051FC80::clear();
// submitted: 68656c6c; model claude-opus-5-6
