#include <hash_set>

typedef std::hashtable<unsigned short, unsigned short, std::hash<unsigned short>, std::_Identity<unsigned short>, std::equal_to<unsigned short>, std::allocator<unsigned short> > tTable;
template std::_Hashtable_node<unsigned short> * tTable::_M_find(const unsigned short &) const;
// @place 0070F000 ?_M_find@?$hashtable@GGU?$hash@G@_STL@@U?$_Identity@G@2@U?$equal_to@G@2@V?$allocator@G@2@@_STL@@ABEPAU?$_Hashtable_node@G@2@ABG@Z
// submitted: 68656c6c; model claude-opus-5-6
