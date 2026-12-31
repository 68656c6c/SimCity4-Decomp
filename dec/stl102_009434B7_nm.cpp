// flags: o1
// The original expands the allocation, here _STLP_alloc_proxy::allocate is called (docs/stl-setup.md); taken from SndSTLInstances.cpp.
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
template <int K> struct L { bool operator()(u32 a, u32 b) const { return a < b; } };
template <class T, int K> struct A : public std::allocator<T>
{
	template <class U> struct rebind { typedef A<U, K> other; };
	A() {}
	A(const A &) {}
	template <class U> A(const A<U, K> &) {}
};
#include "cRZString.h"
template <int K> struct LR { bool operator()(const cRZString &a, const cRZString &b) const { return a < b; } };
template class std::vector<cRZString, A<cRZString, 1> >;
template class std::vector<cRZString, A<cRZString, 2> >;
template class std::vector<cRZString, A<cRZString, 3> >;
template class std::vector<cRZString, A<cRZString, 4> >;
template class std::vector<cRZString, A<cRZString, 5> >;
template class std::vector<cRZString, A<cRZString, 6> >;
template class std::list<cRZString, A<cRZString, 1> >;
template class std::list<cRZString, A<cRZString, 2> >;
template class std::list<cRZString, A<cRZString, 3> >;
template class std::list<cRZString, A<cRZString, 4> >;
template class std::list<cRZString, A<cRZString, 5> >;
template class std::list<cRZString, A<cRZString, 6> >;
template class std::map<u32, cRZString, L<1> >;
template class std::map<u32, cRZString, L<2> >;
template class std::map<u32, cRZString, L<3> >;
template class std::map<u32, cRZString, L<4> >;
template class std::map<u32, cRZString, L<5> >;
template class std::map<u32, cRZString, L<6> >;
template class std::map<cRZString, u32, LR<1> >;
template class std::map<cRZString, u32, LR<2> >;
template class std::map<cRZString, u32, LR<3> >;
template class std::map<cRZString, u32, LR<4> >;
template class std::map<cRZString, u32, LR<5> >;
template class std::map<cRZString, u32, LR<6> >;
template class std::map<cRZString, void *, LR<1> >;
template class std::map<cRZString, void *, LR<2> >;
template class std::map<cRZString, void *, LR<3> >;
template class std::map<cRZString, void *, LR<4> >;
template class std::map<cRZString, void *, LR<5> >;
template class std::map<cRZString, void *, LR<6> >;
template class std::map<cRZString, cRZString, LR<1> >;
template class std::map<cRZString, cRZString, LR<2> >;
template class std::map<cRZString, cRZString, LR<3> >;
template class std::map<cRZString, cRZString, LR<4> >;
template class std::map<cRZString, cRZString, LR<5> >;
template class std::map<cRZString, cRZString, LR<6> >;
template class std::set<cRZString, LR<1> >;
template class std::set<cRZString, LR<2> >;
template class std::set<cRZString, LR<3> >;
template class std::set<cRZString, LR<4> >;
template class std::set<cRZString, LR<5> >;
template class std::set<cRZString, LR<6> >;
template class std::vector<std::pair<u32, std::string>, A<std::pair<u32, std::string>, 1> >;
template class std::vector<std::pair<u32, std::string>, A<std::pair<u32, std::string>, 2> >;
template class std::vector<std::pair<u32, std::string>, A<std::pair<u32, std::string>, 3> >;
template class std::vector<std::pair<u32, std::string>, A<std::pair<u32, std::string>, 4> >;
template class std::vector<std::pair<u32, std::string>, A<std::pair<u32, std::string>, 5> >;
template class std::vector<std::pair<u32, std::string>, A<std::pair<u32, std::string>, 6> >;
template class std::map<std::pair<u32, u32>, u32, std::less<std::pair<u32, u32> > >;

struct cAutoRefI
{
	cIGZUnknown *p;
	cAutoRefI() : p(0) {}
	cAutoRefI(const cAutoRefI &o);
	~cAutoRefI() { if (p) p->Release(); }
	cAutoRefI &operator=(const cAutoRefI &o);
};
bool operator==(const cAutoRefI &, const cAutoRefI &);
bool operator<(const cAutoRefI &, const cAutoRefI &);
template class std::map<u32, cAutoRefI>;
template class std::map<int, cAutoRefI>;
template class std::vector<cAutoRefI>;
template class std::vector<std::pair<u32, u32> >;
// @place 009434B7 ??$_M_allocate_and_copy@PBUcAutoRefI@@@?$vector@UcAutoRefI@@V?$allocator@UcAutoRefI@@@_STL@@@_STL@@IAEPAUcAutoRefI@@IPBU2@0@Z
