#include <hash_map>

typedef std::hash_map<unsigned long, unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long>, std::allocator<std::pair<const unsigned long, unsigned long> > > tContainer;
template unsigned long & tContainer::operator[](const unsigned long &);
// @place 004F8D30 ??A?$hash_map@KKU?$hash@K@_STL@@U?$equal_to@K@2@V?$allocator@U?$pair@$$CBKK@_STL@@@2@@_STL@@QAEAAKABK@Z
