#include <hash_set>

typedef std::hashtable<unsigned long, unsigned long, std::hash<unsigned long>, std::_Identity<unsigned long>, std::equal_to<unsigned long>, std::allocator<unsigned long> > tTable;
template void tTable::erase(const std::_Ht_iterator<unsigned long, std::_Const_traits<unsigned long>, unsigned long, std::hash<unsigned long>, std::_Identity<unsigned long>, std::equal_to<unsigned long>, std::allocator<unsigned long> > &);
// @place 00489CF0 ?erase@?$hashtable@KKU?$hash@K@_STL@@U?$_Identity@K@2@U?$equal_to@K@2@V?$allocator@K@2@@_STL@@QAEXABU?$_Ht_iterator@KU?$_Const_traits@K@_STL@@KU?$hash@K@2@U?$_Identity@K@2@U?$equal_to@K@2@V?$allocator@K@2@@2@@Z
