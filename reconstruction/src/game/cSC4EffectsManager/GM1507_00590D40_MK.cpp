#include <vector>
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cSC4EffectDescription::cSC4EffectDescription (mac 0075cbfe, calls) */

struct g88CB { virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void Init(); };
struct g88C {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual int AddRef(); virtual int Release(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void Setup(void* owner);
    g88CB sub;
    char pad_0x8[0x280 - 8];
    g88C();
};
template <class T> struct ARef0D40 {
    T* p;
    ARef0D40(T* q) : p(q) { if (p) p->AddRef(); }
    ARef0D40(const ARef0D40& o) : p(o.p) { if (p) p->AddRef(); }
    ~ARef0D40() { if (p) p->Release(); }
    ARef0D40& operator=(const ARef0D40& o);
    operator T*() const { return p; }
};
struct Pool0D40 {
    char unknown_0x00[0xc30];
    std::vector<ARef0D40<g88C> > objs;
    std::vector<unsigned long> used;
    std::vector<unsigned long> freeIdx;
    char pad_0xc54[0xca0 - 0xc54];
    int owner;
    g88C* Alloc();
};
#pragma code_seg(".text$00590D40")
g88C* Pool0D40::Alloc()
{
    if (!freeIdx.empty())
    {
        unsigned long idx = freeIdx.back();
        freeIdx.pop_back();
        used.push_back(idx);
        return objs[idx];
    }
    g88C* p = new g88C;
    p->sub.Init();
    p->Setup(&owner);
    used.push_back(objs.size());
    ARef0D40<g88C> ref(p);
    objs.push_back(ref);
    return p;
}
#pragma code_seg()
// @place 0058FF70 ?_M_insert_overflow@?$vector@U?$ARef0D40@Ug88C@@@@V?$allocator@U?$ARef0D40@Ug88C@@@@@_STL@@@_STL@@IAEXPAU?$ARef0D40@Ug88C@@@@ABU3@ABU__false_type@2@I_N@Z
