// @place 005BB420 ?erase@?$hashtable@U?$pair@$$CBIUtValue_005BB420@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBIUtValue_005BB420@@@_STL@@U?$_Const_traits@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@@2@@Z
// STLport's hashtable<>::erase(const const_iterator &), instantiated from the library headers. The members of the value come from its destructor in 0x005BB390.
#include <hash_map>
#include <vector>

struct tValue_005BB420
{
	std::vector<int> first, second, third;
};

typedef std::pair<const unsigned int, tValue_005BB420> tPair_005BB420;
typedef std::hashtable<tPair_005BB420, unsigned int, std::hash<unsigned int>, std::_Select1st<tPair_005BB420>, std::equal_to<unsigned int>, std::allocator<tPair_005BB420> > tHashTable_005BB420;

template void tHashTable_005BB420::erase(const tHashTable_005BB420::const_iterator &);
// @place 005BB390 ?_M_delete_node@?$hashtable@U?$pair@$$CBIUtValue_005BB420@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@@_STL@@AAEXPAU?$_Hashtable_node@U?$pair@$$CBIUtValue_005BB420@@@_STL@@@2@@Z
