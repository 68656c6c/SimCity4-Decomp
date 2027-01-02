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
typedef std::pair<const cRZString, u32> StrPair;
typedef std::_Rb_tree<cRZString, StrPair, std::_Select1st<StrPair>, LQF62, AF62<StrPair, 1> > StrTree1;
typedef std::_Rb_tree<cRZString, StrPair, std::_Select1st<StrPair>, LQF62, AF62<StrPair, 2> > StrTree2;
typedef std::_Rb_tree<cRZString, StrPair, std::_Select1st<StrPair>, LQF62, AF62<StrPair, 3> > StrTree3;
#define INSERT_UNIQUE_X(TREE) \
template<> std::pair<TREE::iterator, bool> TREE::insert_unique(const TREE::value_type &v) \
{ \
	_Link_type y = this->_M_header._M_data; \
	_Link_type x = _M_root(); \
	bool comp = true; \
	while (x != 0) \
	{ \
		y = x; \
		comp = _M_key_compare(std::_Select1st<value_type>()(v), _S_key(x)); \
		x = comp ? _S_left(x) : _S_right(x); \
	} \
	iterator j = iterator(y); \
	if (comp) \
	{ \
		if (j == begin()) \
			return std::pair<iterator, bool>(_M_insert(x, y, v), true); \
		else \
			--j; \
	} \
	if (_M_key_compare(_S_key(j._M_node), std::_Select1st<value_type>()(v))) \
		return std::pair<iterator, bool>(_M_insert(x, y, v), true); \
	return std::pair<iterator, bool>(j, false); \
}
#pragma code_seg(".text$0095811B")
INSERT_UNIQUE_X(StrTree1)
#pragma code_seg(".text$00958230")
INSERT_UNIQUE_X(StrTree2)
#pragma code_seg(".text$009582C1")
INSERT_UNIQUE_X(StrTree3)
#pragma code_seg()

template class std::map<cRZString, u32, LQF62, AF62<StrPair, 1> >;
template class std::map<cRZString, u32, LQF62, AF62<StrPair, 2> >;
template class std::map<cRZString, u32, LQF62, AF62<StrPair, 3> >;
// @place 0094C990 ??RLQF62@@QBE_NABVcRZString@@0@Z
