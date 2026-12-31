// @place 0063DA30 ?clear@?$hashtable@U?$pair@$$CBVcRZString@@UtValue_0063DA30@@@_STL@@VcRZString@@UtNameHash_0063DA30@@U?$_Select1st@U?$pair@$$CBVcRZString@@UtValue_0063DA30@@@_STL@@@2@U?$equal_to@VcRZString@@@2@V?$allocator@U?$pair@$$CBVcRZString@@UtValue_0063DA30@@@_STL@@@2@@_STL@@QAEXXZ
#include <string>
#include "cRZString.h"
#include <vector>
#include <hash_map>

struct tNameHash_0063DA30
{
	size_t operator()(const cRZString &name) const;
};

struct tValue_0063DA30
{
	std::vector<int> first;
	std::vector<int> second;
};

typedef std::pair<const cRZString, tValue_0063DA30> tPair_0063DA30;
typedef std::hashtable<tPair_0063DA30, cRZString, tNameHash_0063DA30, std::_Select1st<tPair_0063DA30>, std::equal_to<cRZString>, std::allocator<tPair_0063DA30> > tHashTable_0063DA30;

template void tHashTable_0063DA30::clear();
// submitted: 68656c6c; model claude-opus-5-6
