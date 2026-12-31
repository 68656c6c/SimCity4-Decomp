#include <hash_set>

typedef std::hash_set<unsigned short, std::hash<unsigned short>, std::equal_to<unsigned short>, std::allocator<unsigned short> > tContainer;
template std::pair<std::_Ht_iterator<unsigned short, std::_Const_traits<unsigned short>, unsigned short, std::hash<unsigned short>, std::_Identity<unsigned short>, std::equal_to<unsigned short>, std::allocator<unsigned short> >, bool> tContainer::insert(const unsigned short &);
// @place 0060E210 ?insert@?$hash_set@GU?$hash@G@_STL@@U?$equal_to@G@2@V?$allocator@G@2@@_STL@@QAE?AU?$pair@U?$_Ht_iterator@GU?$_Const_traits@G@_STL@@GU?$hash@G@2@U?$_Identity@G@2@U?$equal_to@G@2@V?$allocator@G@2@@_STL@@_N@2@ABG@Z
