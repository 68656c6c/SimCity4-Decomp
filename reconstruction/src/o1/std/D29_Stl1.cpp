// flags: o1
// Template sweep (tools/tsgen.py): STLport containers in code-identical
// variants (comparator L<k>, string comparator LS<k>, hash H<k>, allocator
// A<T,k>), so one member can be placed at each of the original's copies.
#include <string>
#include <map>
#include <set>
#include <vector>
#include <list>
#include <deque>
#include <hash_map>
#include <hash_set>
#include <utility>

typedef unsigned int u32;
template <class T, int K> struct A : public std::allocator<T>
{
	template <class U> struct rebind { typedef A<U, K> other; };
	A() {}
	A(const A &) {}
	template <class U> A(const A<U, K> &) {}
};
#include "cRZString.h"
template <int N> struct S { u32 d[N]; };
template <int N> inline bool operator==(const S<N> &a, const S<N> &b) { return a.d[0] == b.d[0]; }
template <int N> inline bool operator<(const S<N> &a, const S<N> &b) { return a.d[0] < b.d[0]; }
template class std::vector<S<9>, A<S<9>, 1> >;
// @place 00897F04 ?_M_insert_overflow@?$vector@U?$S@$08@@U?$A@U?$S@$08@@$00@@@_STL@@IAEXPAU?$S@$08@@ABU3@ABU__false_type@2@I_N@Z
// @place 00896CC2 ??$_Construct@U?$S@$08@@U1@@_STL@@YAXPAU?$S@$08@@ABU1@@Z
// @place 00896CD8 ??$__uninitialized_fill_n@PAU?$S@$08@@IU1@@_STL@@YAPAU?$S@$08@@PAU1@IABU1@ABU__false_type@0@@Z
// @place 008975D1 ??$__uninitialized_copy@PAU?$S@$08@@PAU1@@_STL@@YAPAU?$S@$08@@PAU1@00ABU__false_type@0@@Z
