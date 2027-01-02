#include <vector>
#include "cRZString.h"
#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern char g_vtString_0052DC40[];
struct IU_0052DC40 {
    virtual void QI_0052DC40();
    virtual void AddRef();
    virtual void Release();
};
struct App_0052DC40 : IU_0052DC40 {
    V16 V1 V1
    virtual char Slot21();
    V16
    virtual char* Slot38();
};
struct Notify : IU_0052DC40 { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Sub(void* a, unsigned id); };
struct Trig_0052DC40 : IU_0052DC40 {
    virtual void Add(unsigned id, const cRZString& s);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Reg(void* a, int b);
};
struct Disp_0052DC40 : IU_0052DC40 { void ShowAll(int a, unsigned char b); };
struct Src1_0052DC40 : IU_0052DC40 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual Disp_0052DC40* Get(); };
struct Src2_0052DC40 : IU_0052DC40 { V64 V4 virtual IU_0052DC40* Get(); };
struct Svc_0052DC40 : IU_0052DC40 { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Get(unsigned a, unsigned b, void* out); };
extern App_0052DC40* DAT_00b43c94_0052DC40;
extern Trig_0052DC40* DAT_00b43cac_0052DC40;
extern Notify* DAT_00b43ccc_0052DC40;
extern Src1_0052DC40* DAT_00b43d04_0052DC40;
extern IU_0052DC40* DAT_00b43d44_0052DC40;
extern IU_0052DC40* DAT_00b43d4c_0052DC40;
extern IU_0052DC40* DAT_00b43d48_0052DC40;
extern IU_0052DC40* DAT_00b43d50_0052DC40;
extern IU_0052DC40* DAT_00b43d08_0052DC40;
extern Src2_0052DC40* DAT_00b43cec_0052DC40;
extern IU_0052DC40* DAT_00b43ce8_0052DC40;
extern const char* DAT_00b09ac0_0052DC40;
Notify* FUN_00602600_0052DC40();
Svc_0052DC40* FUN_008793ec_0052DC40();
extern "C" void FUN_0068c180_0052DC40(void* t, const char* n, int a, int b, int c, void* p);
extern "C" void FUN_0058de80_0052DC40(void* f, const char* n, void* g, void* t, int a, void* u, void* p);
extern "C" void FUN_00524970_0052DC40(void* v, const char* n, void* f, void* t, int a, int b, void* p);
extern "C" void fn_524760_0052DC40(); extern "C" void fn_525550_0052DC40(); extern "C" void fn_5247e0_0052DC40();
extern "C" void fn_524830_0052DC40(); extern "C" void fn_524560_0052DC40(); extern "C" void fn_52db50_0052DC40();
extern "C" void fn_524880_0052DC40(); extern "C" void fn_524910_0052DC40();
struct ScriptP_0052DC40 {
    void* p;
    __forceinline ScriptP_0052DC40() { p = 0; Svc_0052DC40* s = FUN_008793ec_0052DC40(); if (s) s->Get(0xebe0e860, 0xe898ed03, &p); }
    ~ScriptP_0052DC40();
};
template <class T> struct RP_0052DC40 {
    T* p;
    __forceinline void Set(T* q) {
        T* old = p;
        if (q != old) {
            if (q) q->AddRef();
            p = q;
            if (old) old->Release();
        }
    }
};
struct ARC_0052DC40 {
    IU_0052DC40* p;
    __forceinline ARC_0052DC40(IU_0052DC40* q) : p(q) { if (p) p->AddRef(); }
    __forceinline ARC_0052DC40(const ARC_0052DC40& o) : p(o.p) { if (p) p->AddRef(); }
    __forceinline ~ARC_0052DC40() { if (p) p->Release(); }
};
struct WMap_0052DC40 { short* idx(const int& k); };
#define PUSH_0052DC40(g) vec.push_back(ARC_0052DC40(g));
#define REG_0052DC40(f, n) { ScriptP_0052DC40 s; FUN_0058de80_0052DC40((void*)f, n, (void*)f, this, 0, this, s.p); }
#define REGV_0052DC40(o, n) { ScriptP_0052DC40 s; FUN_00524970_0052DC40((char*)this + o, n, (void*)fn_524560_0052DC40, this, 2, 0, s.p); }
struct CSM_0052DC40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void Slot31();
    char pad4[0x10];
    char inited;
    char pad15[0xf];
    RP_0052DC40<IU_0052DC40> f24;
    char pad28[0x9c8];
    char f9f0;
    char pad9f1[7];
    std::vector<ARC_0052DC40> vec;
    char pada04[0x1c];
    RP_0052DC40<IU_0052DC40> fa20;
    RP_0052DC40<IU_0052DC40> fa24;
    char pada28[4];
    RP_0052DC40<Disp_0052DC40> fa2c;
    char pada30[4];
    WMap_0052DC40 fa34;
    char pada35[0xc4 - 1 + 0];
    IU_0052DC40* faf8;
    char Init();
};
#pragma code_seg(".text$0052DC40")
char CSM_0052DC40::Init()
{
    if (!inited)
    {
        if (DAT_00b43c94_0052DC40->Slot21())
        {
            Trig_0052DC40* t = DAT_00b43cac_0052DC40;
            if (t)
            {
                t->Reg((char*)this + 4, 0);
                t->Add(0x8c4136db, cRZString(DAT_00b09ac0_0052DC40));
            }
        }
        {
            Notify* n = DAT_00b43ccc_0052DC40;
            if (n != 0)
            {
                void* p4 = (char*)this + 4;
                n->Sub(p4, kSC4MessageInsertOccupant);
                n->Sub(p4, kSC4MessageRemoveOccupant);
                n->Sub(p4, 0x6bb350e4);
                n->Sub(p4, kSC4MessageShowSituationPopup);
                n->Sub(p4, kSC4MessageAdvisors_AdviceAdded);
                n->Sub(p4, kSC4MessageAdvisors_AdviceRemoved);
                n->Sub(p4, kSC4MessageAdvisors_AdviceRemovedAll);
                n->Sub(p4, kSC4MessageMissionEffectStarted);
                n->Sub(p4, 0xac1045ef);
                n->Sub(p4, kSC4MessagePostCityInit);
            }
        }
        if (DAT_00b43d04_0052DC40)
        {
            fa2c.Set(DAT_00b43d04_0052DC40->Get());
        }
        Notify *n_s1 = FUN_00602600_0052DC40();
        if (n_s1)
        {
            n_s1->Sub((char*)this + 4, 0xff);
        }
        PUSH_0052DC40(DAT_00b43d44_0052DC40)
        PUSH_0052DC40(DAT_00b43d4c_0052DC40)
        PUSH_0052DC40(DAT_00b43d48_0052DC40)
        PUSH_0052DC40(DAT_00b43d50_0052DC40)
        fa20.Set(DAT_00b43d08_0052DC40);
        fa24.Set(DAT_00b43cec_0052DC40->Get());
        f24.Set(DAT_00b43ce8_0052DC40);
        {
            ScriptP_0052DC40 s;
            FUN_0068c180_0052DC40(this, "sitmgr", 0, 0, 0, s.p);
        }
        REG_0052DC40(fn_524760_0052DC40, "get_success_count")
        REG_0052DC40(fn_525550_0052DC40, "activate_situation")
        REG_0052DC40(fn_5247e0_0052DC40, "get_current_target")
        REG_0052DC40(fn_524830_0052DC40, "get_active_auto")
        REGV_0052DC40(0xa5c, "num_targets")
        REGV_0052DC40(0xa60, "cur_target_index")
        REG_0052DC40(fn_52db50_0052DC40, "get_target_name")
        REG_0052DC40(fn_524880_0052DC40, "show_CSI")
        REG_0052DC40(fn_524910_0052DC40, "num_targets_remaining")
        Slot31();
        if (fa2c.p)
        {
            fa2c.p->ShowAll(4, (unsigned char)f9f0);
        }
        if (DAT_00b43c94_0052DC40)
        {
            char* a = DAT_00b43c94_0052DC40->Slot38();
            if (a)
            {
                int* it = (int*)(a + 0x1334);
                if (*it)
                {
                    do
                    {
                        *fa34.idx(*it) = 1;
                        it++;
                    }
                    while (*it);
                }
            }
        }
        IU_0052DC40* x = faf8;
        if (x)
        {
            faf8 = 0;
            x->Release();
        }
        inited = 1;
        return 1;
    }
    return 1;
}
#pragma code_seg()
