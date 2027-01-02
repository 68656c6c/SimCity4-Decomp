#include "gzcom.h"
#include "SC4MessageIDs.h"
#define AT(T,o) (*(T*)((char*)this+(o)))
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define RELM_00527AC0(o) { cIGZUnknown* p_ = AT(cIGZUnknown*, o); if (p_) { AT(cIGZUnknown*, o) = 0; p_->Release(); } }
inline void Rel_00527AC0(cIGZUnknown *&p) { cIGZUnknown *t = p; if (t) { p = 0; t->Release(); } }
inline void RelP_00527AC0(cIGZUnknown **p) { cIGZUnknown *t = *p; if (t) { *p = 0; t->Release(); } }
struct Vec_00527AC0 { cIGZUnknown** b; cIGZUnknown** e; void FUN_00527180_00527AC0(cIGZUnknown**, cIGZUnknown**); unsigned size() const { return e - b; } cIGZUnknown*& operator[](unsigned i){ return b[i]; } void clear(){ FUN_00527180_00527AC0(b, e);} };
struct Sub_00527AC0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Reg4(unsigned); virtual void vfn_0x14(); virtual void Unreg(void*, unsigned); virtual void vfn_0x1c(); virtual void Un8(void*, int); };
struct Fac_00527AC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(unsigned, unsigned, void*); };
struct Tgt_00527AC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Set(cIGZUnknown*); };
struct Gm_00527AC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual char IsIt(); };
struct Hld_00527AC0 { void* p; bool FUN_00424e70(); };
extern Sub_00527AC0* DAT_00b43ccc_00527AC0; extern Gm_00527AC0* DAT_00b43c94_00527AC0; extern Sub_00527AC0* DAT_00b43cac_00527AC0;
Sub_00527AC0* FUN_00602600_00527AC0();
Fac_00527AC0* FUN_008793ec_00527AC0();
struct Mgr_00527AC0 {
    virtual char QI_00527AC0(int, cIGZUnknown**);
    V4 V4 V1 V4 V16 V4 V1 V1 V1 V1 virtual void Pre_00527AC0();
    void FUN_00527800_00527AC0(); unsigned FUN_00526e60_00527AC0(); void FUN_005263d0_00527AC0();
    unsigned char Shutdown();
};
#pragma code_seg(".text$00527AC0")
unsigned char Mgr_00527AC0::Shutdown()
{
    {
        void *c_193;
        long i;
        cIGZUnknown *ax;
        if (AT(char, 0x14) != 0)
        {
            cIGZUnknown **c_104;
            cIGZUnknown **c_142;
            Sub_00527AC0 *sub;
            RELM_00527AC0(0xaf8);
            RELM_00527AC0(0xa24);
            RELM_00527AC0(0x24);
            RELM_00527AC0(0xa20);
            RELM_00527AC0(0xa9c);
            RELM_00527AC0(0xa28);
            RELM_00527AC0(0xaa0);
            FUN_00527800_00527AC0();
            {
                for (unsigned i = 0; i < AT(Vec_00527AC0, 0x9f8).size(); i++)
                    Rel_00527AC0(AT(Vec_00527AC0, 0x9f8)[i]);
                AT(Vec_00527AC0, 0x9f8).clear();
            }
            sub = FUN_00602600_00527AC0();
            if (0 != sub)
                sub->Unreg((char*)this + 4, 0xff);
            if (AT(cIGZUnknown*, 0xa2c))
                Rel_00527AC0(AT(cIGZUnknown*, 0xa2c));
            Sub_00527AC0* ms = DAT_00b43ccc_00527AC0;
            if (ms != 0)
            {
                void* me = (char*)this + 4;
                ms->Unreg(me, kSC4MessageInsertOccupant);
                ms->Unreg(me, kSC4MessageRemoveOccupant);
                ms->Unreg(me, 0x6bb350e4);
                ms->Unreg(me, kSC4MessageShowSituationPopup);
                ms->Unreg(me, kSC4MessageAdvisors_AdviceAdded);
                ms->Unreg(me, kSC4MessageAdvisors_AdviceRemoved);
                ms->Unreg(me, kSC4MessageAdvisors_AdviceRemovedAll);
                ms->Unreg(me, kSC4MessageMissionEffectStarted);
                ms->Unreg(me, 0xac1045ef);
                ms->Unreg(me, kSC4MessagePostCityInit);
            }
            Pre_00527AC0();
            FUN_00526e60_00527AC0();
            FUN_005263d0_00527AC0();
            {
                Hld_00527AC0 h;
                c_193 = h.p;
                void* *ps_p = &h.p;
                *ps_p = 0;
                {
                    Fac_00527AC0* c_210 = FUN_008793ec_00527AC0();
                    if (c_210 != 0)
                    {
                        c_210->Get(0xebe0e860, 0xe898ed03, &h);
                    }
                }
                {
                    Tgt_00527AC0* tg = (Tgt_00527AC0*)h.p;
                    if (tg)
                    {
                        cIGZUnknown* tmp = 0;
                        QI_00527AC0(1, (&tmp));
                        tg->Set(tmp);
                        if (tmp)
                        {
                            tmp->Release();
                        }
                    }
                }
                h.FUN_00424e70();
            }
            if (DAT_00b43c94_00527AC0->IsIt())
            {
                Sub_00527AC0* sc = DAT_00b43cac_00527AC0;
                if (sc)
                {
                    sc->Un8((char*)this + 4, 0);
                    sc->Reg4(0x8c4136db);
                }
            }
            AT(char, 0x14) = 0;
        }
    }
    return 1;
}
#pragma code_seg()
