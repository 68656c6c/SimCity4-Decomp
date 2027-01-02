// flags: o1
#include <string>
#include <hash_map>
#include "cRZString.h"
struct HasherH { unsigned operator()(const cRZString &s) const; };   // 0x8FE87E
struct EqH { bool operator()(const cRZString &a, const cRZString &b) const; };   // 0x63C020
typedef std::hash_map<cRZString, cRZString, HasherH, EqH> HM3;
template <int N> struct cUse4 { void Run(HM3 *g, const HM3::value_type &v) { g->insert(v); g->erase(g->find(v.first)); g->erase(v.first); g->find(v.first); } };
template struct cUse4<0>;
// @place 008FFAA6 ?_M_delete_node@?$hashtable@U?$pair@$$CBVcRZString@@V1@@_STL@@VcRZString@@UHasherH@@U?$_Select1st@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@UEqH@@V?$allocator@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@@_STL@@AAEXPAU?$_Hashtable_node@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@@Z
// @place 008FFD78 ?erase@?$hashtable@U?$pair@$$CBVcRZString@@V1@@_STL@@VcRZString@@UHasherH@@U?$_Select1st@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@UEqH@@V?$allocator@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBVcRZString@@V1@@_STL@@U?$_Const_traits@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@VcRZString@@UHasherH@@U?$_Select1st@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@UEqH@@V?$allocator@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@@2@@Z
