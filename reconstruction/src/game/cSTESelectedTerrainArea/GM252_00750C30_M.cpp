#include <hash_map>

typedef std::pair<const unsigned long, unsigned long> tEntry;
typedef std::hashtable<tEntry, unsigned long, std::hash<unsigned long>, std::_Select1st<tEntry>, std::equal_to<unsigned long>, std::allocator<tEntry> > tTable;
template tEntry & tTable::_M_insert(const tEntry &);
// @place 00750C30 ?_M_insert@?$hashtable@U?$pair@$$CBKK@_STL@@KU?$hash@K@2@U?$_Select1st@U?$pair@$$CBKK@_STL@@@2@U?$equal_to@K@2@V?$allocator@U?$pair@$$CBKK@_STL@@@2@@_STL@@QAEAAU?$pair@$$CBKK@2@ABU32@@Z
