#include <hash_set>

typedef std::hashtable<unsigned short, unsigned short, std::hash<unsigned short>, std::_Identity<unsigned short>, std::equal_to<unsigned short>, std::allocator<unsigned short> > tTable;
template void tTable::erase(const std::_Ht_iterator<unsigned short, std::_Const_traits<unsigned short>, unsigned short, std::hash<unsigned short>, std::_Identity<unsigned short>, std::equal_to<unsigned short>, std::allocator<unsigned short> > &);
// @place 0060D1F0 ?erase@?$hashtable@GGU?$hash@G@_STL@@U?$_Identity@G@2@U?$equal_to@G@2@V?$allocator@G@2@@_STL@@QAEXABU?$_Ht_iterator@GU?$_Const_traits@G@_STL@@GU?$hash@G@2@U?$_Identity@G@2@U?$equal_to@G@2@V?$allocator@G@2@@2@@Z
