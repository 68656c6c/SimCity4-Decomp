#include <hash_map>
#include "cRZString.h"

typedef std::pair<const unsigned int, cRZString> tEntry;
typedef std::hashtable<tEntry, unsigned int, std::hash<unsigned int>, std::_Select1st<tEntry>, std::equal_to<unsigned int>, std::allocator<tEntry> > tTable;
template void tTable::_M_delete_node(std::_Hashtable_node<tEntry> *);
// @place 0047EA10 ?_M_delete_node@?$hashtable@U?$pair@$$CBIVcRZString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVcRZString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVcRZString@@@_STL@@@2@@_STL@@AAEXPAU?$_Hashtable_node@U?$pair@$$CBIVcRZString@@@_STL@@@2@@Z
// submitted: 68656c6c; model claude-opus-5-6
