typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define halt_baddata() do{}while(0)
#define swi(x) ((code*)0)
#define SQRT(x) (x)
#define ROUND(x) ((longlong)(x))
#define NAN(x) ((x)!=(x))
#define LOCK() do{}while(0)
#define UNLOCK() do{}while(0)
#define in(x) 0
#define out(x,y) do{}while(0)


#undef in
#undef out
#undef NAN
#undef ROUND
#undef SQRT
#undef swi
#undef LOCK
#undef UNLOCK
#undef halt_baddata
#include <vector>
void RZSTLFree(void *p);
struct I_00573580 { virtual void a0(); virtual void AddRef(); virtual void Release(); };
struct RP_00573580 {
    I_00573580 *p;
    RP_00573580();
    RP_00573580(const RP_00573580 &o) : p(o.p) { if (p) p->AddRef(); }
    ~RP_00573580() { if (p) p->Release(); }
};
struct B_00573580 {
    void *p; int a, b;
    B_00573580();
    ~B_00573580() { if (p) RZSTLFree(p); }
};
struct F_00573580 {
    RP_00573580 a4, a8;
    int pad[5];
    B_00573580 b20, b2c;
    F_00573580();
    F_00573580(const F_00573580 &o);
};
struct T_00573580 { RP_00573580 r; F_00573580 f; char c; };
template class std::vector<T_00573580>;

// @place 00573580 ?_M_insert_overflow@?$vector@UT_00573580@@V?$allocator@UT_00573580@@@_STL@@@_STL@@IAEXPAUT_00573580@@ABU3@ABU__false_type@2@I_N@Z
// @place 00570CC0 ??$__uninitialized_fill_n@PAUT_00573580@@IU1@@_STL@@YAPAUT_00573580@@PAU1@IABU1@ABU__false_type@0@@Z
// @place 00570D10 ??$__uninitialized_copy@PAUT_00573580@@PAU1@@_STL@@YAPAUT_00573580@@PAU1@00ABU__false_type@0@@Z
