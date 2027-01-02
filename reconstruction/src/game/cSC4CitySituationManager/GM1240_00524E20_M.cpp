#include "cSC4CitySituationManager.h"
#include "SC4MessageIDs.h"
struct G143O_00524E20 {
    virtual void a0(); virtual void AddRef(); virtual void Release(); virtual void a3(); virtual void a4();
    virtual void M14(unsigned v);
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10();
    virtual void M2C(unsigned v);
};
struct G143S_00524E20 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void M0C(G143O_00524E20 *o); };
struct G143M_00524E20 { G143O_00524E20 *Ctor_009134D6(); };
void *__cdecl G143New_009133DA(unsigned n);
void __cdecl G143Fn_00506850(cISC4Automaton *automaton, cIGZMessageTarget2 *target);
extern G143S_00524E20 *DAT_00b43ccc;
#pragma code_seg(".text$00524E20")
void cSC4CitySituationManager::StartJoyride(cISC4Automaton *automaton, bool unknown2, cIGZMessageTarget2 *unknown3)
{
    field_0xa98 = unknown2;
    void *m = G143New_009133DA(0x2c);
    G143O_00524E20 *o = m ? ((G143M_00524E20 *)m)->Ctor_009134D6() : 0;
    o->AddRef();
    o->M14(kSC4MessageCitySituationActivationChange);
    o->M2C(1);
    DAT_00b43ccc->M0C(o);
    o->Release();
    G143Fn_00506850(automaton, unknown3);
}
#pragma code_seg()
