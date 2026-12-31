#include <hash_set>
#include "cIGZMessageTarget2.h"
#include "cISC4Automaton.h"
struct cSC4OccupantGroupTemplate_00528ED0 { int GetSituationIndicatorImageId(); };
struct AutoTmpl_00528ED0 { char p[0xc]; cSC4OccupantGroupTemplate_00528ED0* mC; char p10[0x68 - 0x10]; int m68; };
struct cSC4DispatchVehicleView_00528ED0 {
    int TrackOccupant(int occ, int kind, int img, int z);
    bool UntrackOccupant(int v, int z);
};
struct SitSrc_00528ED0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual cSC4DispatchVehicleView_00528ED0* Get22(); };
extern SitSrc_00528ED0* DAT_00b43d04_00528ED0;
struct HashAuto_00528ED0 { size_t operator()(cISC4Automaton* p) const { return (size_t)p; } };
typedef std::hash_set<cISC4Automaton*, HashAuto_00528ED0> AutoSet_00528ED0;
struct SitBase0_00528ED0 { virtual void s0_00528ED0(); };
struct cSC4CitySituationManager_00528ED0 : SitBase0_00528ED0, cIGZMessageTarget2 {
    char pad[0xa08 - 8];
    AutoSet_00528ED0 mTracked;
    void TrackAutomaton(cISC4Automaton* a, int* view, bool track);
};
#pragma code_seg(".text$00528ED0")
void cSC4CitySituationManager_00528ED0::TrackAutomaton(cISC4Automaton* a, int* view, bool track)
{
    cSC4DispatchVehicleView_00528ED0* dv = DAT_00b43d04_00528ED0->Get22();
    if (!dv || !a) return;
    if (track) {
        AutoTmpl_00528ED0* t = reinterpret_cast<AutoTmpl_00528ED0 *>(a->GetAutomataGroup());
        if (!t) return;
        int img;
        if (t->m68) img = t->m68;
        else {
            if (!t->mC) return;
            img = t->mC->GetSituationIndicatorImageId();
        }
        if (!img) return;
        *view = dv->TrackOccupant(reinterpret_cast<int>(a->AsOccupant()), 4, img, 0);
        if (mTracked.count(a) == 0) {
            mTracked.insert(a);
            a->AddCallback(this);
            a->AddRef();
        }
    } else {
        if (*view) {
            dv->UntrackOccupant(*view, 0);
            *view = 0;
            if (mTracked.count(a)) {
                mTracked.erase(a);
                a->RemoveCallback(this);
                a->Release();
            }
        }
    }
}
#pragma code_seg()
