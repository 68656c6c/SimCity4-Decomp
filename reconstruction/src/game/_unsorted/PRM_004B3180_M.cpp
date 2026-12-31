// @place 004B3180 ?erase@?$hashtable@U?$pair@$$CBIUtValue_004B3180@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBIUtValue_004B3180@@@_STL@@U?$_Const_traits@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@@2@@Z
// STLport's hashtable<>::erase(const const_iterator &), instantiated from the library headers. The members of the value come from its destructor in 0x004B2F30.
#include <hash_map>
#include <vector>

struct tCell_004B3180   // 0x10 bytes
{
	std::vector<int> values;
	int field_0x0c;
};

struct tValue_004B3180
{
	tCell_004B3180 cells[4];
};

typedef std::pair<const unsigned int, tValue_004B3180> tPair_004B3180;
typedef std::hashtable<tPair_004B3180, unsigned int, std::hash<unsigned int>, std::_Select1st<tPair_004B3180>, std::equal_to<unsigned int>, std::allocator<tPair_004B3180> > tHashTable_004B3180;

template void tHashTable_004B3180::erase(const tHashTable_004B3180::const_iterator &);
// @place 004B2F30 ?_M_delete_node@?$hashtable@U?$pair@$$CBIUtValue_004B3180@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@@_STL@@AAEXPAU?$_Hashtable_node@U?$pair@$$CBIUtValue_004B3180@@@_STL@@@2@@Z
