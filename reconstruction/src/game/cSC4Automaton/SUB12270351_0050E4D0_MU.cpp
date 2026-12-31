#include <vector>
#include "cGZPersistResourceKey.h"
#include "cISC4Occupant.h"
#include "cIS3DModelInstance.h"
#define S1_0050E4D0(p) virtual void p();
#define S4(p) S1_0050E4D0(p##0) S1_0050E4D0(p##1) S1_0050E4D0(p##2) S1_0050E4D0(p##3)
#define S16(p) S4(p##a) S4(p##b) S4(p##c) S4(p##d)
#define S64_0050E4D0(p) S16(p##A) S16(p##B) S16(p##C) S16(p##D)

class cIS3DModelInstanceAnimated_0050E4D0;

class cIS3DModel_0050E4D0 {
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void SetOwner(class cISC4Occupant *owner);   // +0x10
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void vfn_0x20();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual void SetVisible(bool v);      // +0x38
};

class cIS3DModelInstanceAnimated_0050E4D0 : public virtual cIS3DModelInstance {
public:
    virtual cIS3DModel_0050E4D0 *GetModel();       // +0x0
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2();
    virtual void SetZoomAndRotation(unsigned char zoom, int rot); // +0x20
};

bool __cdecl GetAnimatedModelFromResourceKey_0050E4D0(const cGZPersistResourceKey &key, cIS3DModelInstanceAnimated_0050E4D0 **out);

class SC4ViewUtilities_0050E4D0 {
public:
    void GetZoomAndRotation(int *zoom, int *rot);
};
extern SC4ViewUtilities_0050E4D0 *gViewUtilities_0050E4D0;

template <> void std::vector<cGZPersistResourceKey>::push_back(const cGZPersistResourceKey &key);   // 0x0050DA30

class cAutomatonBase_0050E4D0 { public:
    S64_0050E4D0(a) S4(b) S1_0050E4D0(c0) S1_0050E4D0(c1) S1_0050E4D0(c2)
    virtual void SetHidden_0050E4D0(bool b);            // +0x11c
    S16(d) S16(e) S1_0050E4D0(g0) S1_0050E4D0(g1)
    virtual void UpdateModels_0050E4D0();               // +0x1a8

};
class cSC4Automaton_0050E4D0 : public cAutomatonBase_0050E4D0, public cISC4Occupant {
public:
    cIS3DModelInstanceAnimated_0050E4D0 *AddModelInstance(const cGZPersistResourceKey &key);
    void PositionModelInstance_0050E4D0(cIS3DModelInstance *inst);

    cISC4Occupant *AsOccupant_0050E4D0() { return this; }
    bool IsHidden_0050E4D0() const { return mHidden; }
    char pad08[0x2b];
    unsigned char mFlag0 : 1;
    unsigned char mHidden : 1;      // +0x33 bit 1
    unsigned char mFlagsHi : 6;
    char pad34[0x8c];
    std::vector<cGZPersistResourceKey> mKeys;  // +0xc0
    char padcc[0x44];
    std::vector<cIS3DModelInstanceAnimated_0050E4D0 *> mModels;   // +0x110
    cGZPersistResourceKey mKey;     // +0x11c
    unsigned long mInstance;        // +0x128
};

#pragma code_seg(".text$0050E4D0")
cIS3DModelInstanceAnimated_0050E4D0 *cSC4Automaton_0050E4D0::AddModelInstance(const cGZPersistResourceKey &key)
{
    cIS3DModelInstanceAnimated_0050E4D0 *model = 0;
    if (key.instance != 0)
    {
        if (mKey.instance == 0)
        {
            mKey = key;
            mInstance = mKey.instance;
        }
        bool hidden = mHidden;
        if (hidden)
        {
            SetHidden_0050E4D0(false);
        }
        if (GetAnimatedModelFromResourceKey_0050E4D0(key, &model))
        {
            cIS3DModel_0050E4D0 *m = model->GetModel();
            // codegen-only: named owner pointer, as in the integrated 0050E8B0 before the same calls; m->SetOwner(this) gives rel 0.360
            cISC4Occupant *owner = this;
            m->SetOwner(owner);
            m->SetVisible(true);
            int zoom, rot;
            gViewUtilities_0050E4D0->GetZoomAndRotation(&zoom, &rot);
            model->SetZoomAndRotation(zoom, rot);
            PositionModelInstance_0050E4D0(model);
            mModels.push_back(model);
            mKeys.push_back(key);
        }
        if (hidden)
        {
            SetHidden_0050E4D0(true);
        }
        UpdateModels_0050E4D0();
    }
    return model;
}
#pragma code_seg()
