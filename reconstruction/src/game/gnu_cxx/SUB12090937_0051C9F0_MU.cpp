#include <hash_map>
#include <string>

typedef std::pair<const std::string, int> tEntry;
typedef std::hashtable<tEntry, std::string, std::hash<std::string>, std::_Select1st<tEntry>, std::equal_to<std::string>, std::allocator<tEntry> > tTable;
template std::_Hashtable_node<tEntry> * tTable::_M_find(const std::string &) const;
// @place 0051C9F0 ?_M_find@?$hashtable@U?$pair@$$CBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@H@_STL@@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@U?$hash@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@2@U?$_Select1st@U?$pair@$$CBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@H@_STL@@@2@U?$equal_to@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@H@_STL@@@2@@_STL@@ABEPAU?$_Hashtable_node@U?$pair@$$CBV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@H@_STL@@@2@ABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@Z
// submitted: noratheexplora; model claude-opus-5-5
