// @place 005845D0 ?erase@?$hashtable@U?$pair@$$CBIV?$vector@HV?$allocator@H@_STL@@@_STL@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIV?$vector@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIV?$vector@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBIV?$vector@HV?$allocator@H@_STL@@@_STL@@@_STL@@U?$_Const_traits@U?$pair@$$CBIV?$vector@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIV?$vector@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIV?$vector@HV?$allocator@H@_STL@@@_STL@@@_STL@@@2@@2@@Z
// STLport's hashtable<>::erase(const const_iterator &), instantiated from the library headers. The value is a vector.
#include <hash_map>
#include <vector>

typedef std::pair<const unsigned int, std::vector<int> > tPair_005845D0;
typedef std::hashtable<tPair_005845D0, unsigned int, std::hash<unsigned int>, std::_Select1st<tPair_005845D0>, std::equal_to<unsigned int>, std::allocator<tPair_005845D0> > tHashTable_005845D0;

template void tHashTable_005845D0::erase(const tHashTable_005845D0::const_iterator &);
// submitted: 68656c6c; model claude-opus-5-6
