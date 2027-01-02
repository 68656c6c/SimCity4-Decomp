// flags: o1
// map<cRZString, unsigned> with three string comparator copies (names inferred): _M_insert and the begin()-branch
// variant of insert_unique (the original passes __x, the project's STLport header __y), as in three translation units.
#include <string.h>
#include <string>
#include <map>
#include <utility>
#include "gzcom.h"
#include "cRZString.h"

typedef unsigned int u32;
bool __cdecl StrLessPtrF62(const std::string *a, const std::string *b);   // 0x004B5CA0 (operator< on two basic_strings, game-code copy)
struct LQF62 { bool operator()(const cRZString &a, const cRZString &b) const { const cRZString *pa = &a; const cRZString *pb = &b; return StrLessPtrF62(pa, pb); } };
template <class T, int K> struct AF62 : public std::allocator<T>
{
	template <class U> struct rebind { typedef AF62<U, K> other; };
	AF62() {}
	AF62(const AF62 &) {}
	template <class U> AF62(const AF62<U, K> &) {}
};
struct V93 { u32 v; };
typedef std::pair<const cRZString, V93> StrPair;
typedef std::_Rb_tree<cRZString, StrPair, std::_Select1st<StrPair>, LQF62, AF62<StrPair, 3> > StrTree3;
template class std::map<cRZString, V93, LQF62, AF62<StrPair, 3> >;
// @place 0095628A ?_M_create_node@?$_Rb_tree@VcRZString@@U?$pair@$$CBVcRZString@@UV93@@@_STL@@U?$_Select1st@U?$pair@$$CBVcRZString@@UV93@@@_STL@@@3@ULQF62@@U?$AF62@U?$pair@$$CBVcRZString@@UV93@@@_STL@@$02@@@_STL@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVcRZString@@UV93@@@_STL@@@2@ABU?$pair@$$CBVcRZString@@UV93@@@2@@Z
