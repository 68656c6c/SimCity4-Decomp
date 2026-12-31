#include <hash_map>
#include "cRZString.h"

typedef std::pair<const unsigned int, cRZString> tEntry;
typedef std::hashtable<tEntry, unsigned int, std::hash<unsigned int>, std::_Select1st<tEntry>, std::equal_to<unsigned int>, std::allocator<tEntry> > tTable;
template void tTable::erase(const std::_Ht_iterator<tEntry, std::_Const_traits<tEntry>, unsigned int, std::hash<unsigned int>, std::_Select1st<tEntry>, std::equal_to<unsigned int>, std::allocator<tEntry> > &);
// @place 00699F70 ?erase@?$hashtable@U?$pair@$$CBIVcRZString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVcRZString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVcRZString@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBIVcRZString@@@_STL@@U?$_Const_traits@U?$pair@$$CBIVcRZString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVcRZString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVcRZString@@@_STL@@@2@@2@@Z
