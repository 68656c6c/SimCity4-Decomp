//@@block 00497F60
#include <string>
#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
typedef unsigned int uint;
extern char PTR_FUN_00a80810[];
struct RZS2 {
    void *vt;
    std::string s;
    int x;
    __forceinline RZS2(const std::string &o) : s(o) { vt = PTR_FUN_00a80810; x = 0; }
    __forceinline ~RZS2() { vt = PTR_FUN_00a80810; }
};
extern std::string DAT_00b2170c;
bool __cdecl FUN_0091bf93(const RZS2 &, bool);
struct IName { V1 V1 V1 V1 V1 virtual const char *Name(); };
struct IRegion { virtual int QI(int, int); virtual int AddRef(); virtual int Release(); V1 V1 virtual IName *Info(); V4 virtual void Detach(); };
struct RefR {
    IRegion *p;
    RefR(const RefR &o) : p(o.p) { if (p) p->AddRef(); }
    ~RefR() { if (p) p->Release(); }
    RefR &operator=(const RefR &o);
    IRegion *operator->() const { return p; }
};
struct Nation {
    V4 V4 V1 virtual void SetCurrent(uint);
    char pad_0x4[0x10];
    std::vector<RefR> regions;
    uint m20;
    void DeleteRegion(uint idx);
};
#pragma code_seg(".text$00497F60")
void Nation::DeleteRegion(uint idx)
{
    SetCurrent(idx);
    regions[idx]->Detach();
    if (m20 == idx)
    {
        if (m20 == regions.size() - 1)
            SetCurrent(m20 - 1);
        else
            SetCurrent(m20 + 1);
    }
    FUN_0091bf93(RZS2(DAT_00b2170c + regions[idx]->Info()->Name()), false);
    regions.erase(regions.begin() + idx);
    if (m20 > idx)
        m20--;
}
#pragma code_seg()




