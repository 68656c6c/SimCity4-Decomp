#include <list>
struct Sub873_006B91D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual int f50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual int f60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74();
    virtual void f78(int); };
struct Zone873_006B91D0 { char unknown_0x00[0x29]; char active; void UpdateSurrounding(int* c); int GetCap(); };
#pragma pack(push, 4)
struct LD873_006B91D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual __int64 f20();
    char unknown_0x04[0x1c]; Sub873_006B91D0* sub; char unknown_0x24[0xc]; std::list<Zone873_006B91D0*> zones; char unknown_0x34[4]; __int64 target; int m40; int m44;
    void Record_006B91D0(unsigned int id, int v); void UpdateBudget_006B91D0(); void UpdateCapacity_006B91D0(); void DoMonthlySimulation();
};
#pragma pack(pop)
extern unsigned int g_cap873_006B91D0;
inline int Pos873_006B91D0(int v) { if (v < 0) v = 0; return v; }
inline int Clamp2_006B91D0(int c) { if (c < 0) return 0; if ((unsigned)c > g_cap873_006B91D0) return g_cap873_006B91D0; return c; }
__forceinline void Clamp873_006B91D0(int &c) { if (c < 0) c = 0; else if ((unsigned)c > g_cap873_006B91D0) c = g_cap873_006B91D0; }
#pragma code_seg(".text$006B91D0")
void LD873_006B91D0::DoMonthlySimulation()
{
    if (zones.empty())
    {
        Record_006B91D0(0x2a8c4696, m40);
        int a = sub->f60();
        if (a < 0)
            a = 0;
        int b = sub->f50();
        if (b < 0)
            b = 0;
        Record_006B91D0(0x2a8c4697, m44 + b + a);
        UpdateBudget_006B91D0();
        sub->f78(0);
        return;
    }
    std::list<Zone873_006B91D0*>::iterator it = zones.begin();
    std::list<Zone873_006B91D0*>::iterator end = zones.end();
    __int64 cur = f20();
    int c = Pos873_006B91D0(sub->f50());
    Clamp873_006B91D0(c);
    __int64 t = target;
    if (t > 0 && cur < t)
        c = (int)((double)cur / (double)t * c);
    int total = 0;
    for (; it != end; ++it)
    {
        Zone873_006B91D0* z = *it;
        z->UpdateSurrounding(&c);
        if (z->active)
            total += z->GetCap();
    }
    sub->f78(total);
    UpdateBudget_006B91D0();
    UpdateCapacity_006B91D0();
    Record_006B91D0(0x2a8c4696, m40);
    int a2 = sub->f60();
    if (a2 < 0)
        a2 = 0;
    int b2 = sub->f50();
    if (b2 < 0)
        b2 = 0;
    Record_006B91D0(0x2a8c4697, m44 + b2 + a2);
}
#pragma code_seg()
