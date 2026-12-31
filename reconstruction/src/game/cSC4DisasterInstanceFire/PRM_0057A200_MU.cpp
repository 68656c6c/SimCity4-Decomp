#include <list>
#include <set>
#include "gzcom.h"
#define WP_(a,b) a##b
#define WP(a,b) WP_(a,b)
#define W1 virtual void WP(wslot,__COUNTER__)();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
struct IFire_A200_0057A200 { virtual void f0_0057A200(); };
struct cSC4Fire_A200_0057A200 : cIGZUnknown, IFire_A200_0057A200 {};
template <class T> struct AutoRef_A200_0057A200 {
    T *p;
    AutoRef_A200_0057A200(const AutoRef_A200_0057A200 &o) : p(o.p) { if (p) p->AddRef(); }
    ~AutoRef_A200_0057A200() { if (p) p->Release(); }
    operator T *() const { return p; }
};
struct OccMgr_A200_0057A200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void Remove(IFire_A200_0057A200 *, int, int); };
struct Listener_A200_0057A200 { int x; };
struct SimMgr_A200_0057A200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void RemoveListener(Listener_A200_0057A200 *); };
struct cISC4City_A200_0057A200 { W16 W16 W1 W1 virtual OccMgr_A200_0057A200 *GetOccupantManager(); W16 W16 W4 W1 virtual SimMgr_A200_0057A200 *GetSimulator(); };
extern cISC4City_A200_0057A200 *g_City_b43cec_0057A200;
struct Base_A200_0057A200 { virtual void v0_0057A200(); int pad[2]; };
struct cSC4DisasterInstanceFire_0057A200 : Base_A200_0057A200, Listener_A200_0057A200 {
    char pad[0xe0 - 0x10];
    std::list<AutoRef_A200_0057A200<cSC4Fire_A200_0057A200> > fires;
    char pad_0xe4[0xf0 - 0xe4];
    std::set<unsigned long> cells;
    void SendIgnitionMessage_0057A200(IFire_A200_0057A200 *, bool);
    bool KillAllFires();
};
#pragma code_seg(".text$0057A200")
bool cSC4DisasterInstanceFire_0057A200::KillAllFires()
{
    cISC4City_A200_0057A200 *city = g_City_b43cec_0057A200;
    if (!city)
    {
        return false;
    }
    while (!fires.empty())
    {
        std::list<AutoRef_A200_0057A200<cSC4Fire_A200_0057A200> >::iterator it = fires.begin();
        cSC4Fire_A200_0057A200 *f = *it;
        SendIgnitionMessage_0057A200(f, false);
        city->GetOccupantManager()->Remove(f, 1, 0);
        fires.erase(it);
    }
    city->GetSimulator()->RemoveListener(this);
    cells.clear();
    return false;
}
#pragma code_seg()
