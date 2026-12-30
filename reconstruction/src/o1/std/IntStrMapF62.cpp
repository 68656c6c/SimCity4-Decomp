// flags: o1
// map<int, cRZString> (names inferred): _M_insert and the begin()-branch variant of insert_unique
// (the original passes __x, the project's STLport header __y).
#include <string.h>
#include <string>
#include <map>
#include <utility>
#include "gzcom.h"
#include "cRZString.h"

template <int K> struct LIF62 { bool operator()(const int &a, const int &b) const { return a < b; } };
typedef std::pair<const int, cRZString> IntStrPair;
typedef std::_Rb_tree<int, IntStrPair, std::_Select1st<IntStrPair>, LIF62<1>, std::allocator<IntStrPair> > IntStrTree1;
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
#pragma code_seg(".text$009581AC")
INSERT_UNIQUE_X(IntStrTree1)
#pragma code_seg()

template class std::map<int, cRZString, LIF62<1> >;
