// @place 007188A0 ?erase@?$hashtable@U?$pair@$$CBIUtValue_007188A0@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_007188A0@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_007188A0@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBIUtValue_007188A0@@@_STL@@U?$_Const_traits@U?$pair@$$CBIUtValue_007188A0@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIUtValue_007188A0@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIUtValue_007188A0@@@_STL@@@2@@2@@Z
// STLport's hashtable<>::erase(const const_iterator &), instantiated from the library headers. The value has a vector 0x1c bytes in.
#include <hash_map>
#include <vector>

struct tValue_007188A0   // 0x28 bytes
{
	int fields[7];
	std::vector<int> values;
};

typedef std::pair<const unsigned int, tValue_007188A0> tPair_007188A0;
typedef std::hashtable<tPair_007188A0, unsigned int, std::hash<unsigned int>, std::_Select1st<tPair_007188A0>, std::equal_to<unsigned int>, std::allocator<tPair_007188A0> > tHashTable_007188A0;

template void tHashTable_007188A0::erase(const tHashTable_007188A0::const_iterator &);
// submitted: 68656c6c; model claude-opus-5-6
