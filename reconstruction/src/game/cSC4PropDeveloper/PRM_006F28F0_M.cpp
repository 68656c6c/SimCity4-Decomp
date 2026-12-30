// @place 006F28F0 ?erase@?$hashtable@U?$pair@$$CBIV?$list@HV?$allocator@H@_STL@@@_STL@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIV?$list@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIV?$list@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBIV?$list@HV?$allocator@H@_STL@@@_STL@@@_STL@@U?$_Const_traits@U?$pair@$$CBIV?$list@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIV?$list@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIV?$list@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@@2@@Z
// STLport's hashtable<>::erase(const const_iterator &), instantiated from the library headers. The value is a list.
#include <hash_map>
#include <list>

typedef std::pair<const unsigned int, std::list<int> > tPair_006F28F0;
typedef std::hashtable<tPair_006F28F0, unsigned int, std::hash<unsigned int>, std::_Select1st<tPair_006F28F0>, std::equal_to<unsigned int>, std::allocator<tPair_006F28F0> > tHashTable_006F28F0;

template void tHashTable_006F28F0::erase(const tHashTable_006F28F0::const_iterator &);
// submitted: 68656c6c; model claude-opus-5-6
