// @place 007EDE50 ?clear@?$_List_base@UE265_007EDE50@@V?$allocator@UE265_007EDE50@@@_STL@@@_STL@@QAEXXZ
#include <list>
void RZSTLFree(void *block);
struct H265_007EDE50 { void* p; ~H265_007EDE50() { if (p) RZSTLFree(p); } };
struct Y265_007EDE50 { virtual ~Y265_007EDE50() {} H265_007EDE50 h; int u, v, w; };
struct E265_007EDE50 { int d, e; Y265_007EDE50 a; Y265_007EDE50 b; };
bool operator==(const E265_007EDE50&, const E265_007EDE50&); bool operator<(const E265_007EDE50&, const E265_007EDE50&);
template class std::list<E265_007EDE50>;
