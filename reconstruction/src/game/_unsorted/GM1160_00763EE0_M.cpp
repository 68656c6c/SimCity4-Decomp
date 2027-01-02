#include "SC4MessageIDs.h"
struct Obj76 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int Id(); };
struct Msg76 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void S5(unsigned v);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void S11(unsigned v);
    Msg76* FUN_009134d6();
};
void* __cdecl FUN_009133da(unsigned n);
struct Svc76 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Post(Msg76* m); };
extern Svc76* DAT_00b43ccc;
struct B0_76 { virtual void b0(); int x; };
struct Tgt76 { virtual bool DoWinProcMessage(int id, unsigned* m); };
struct C76 : B0_76, Tgt76 {
    int pad;
    Obj76* m10;
    bool DoWinProcMessage(int id, unsigned* m);
    void FUN_00763d50();
    void FUN_00763b90(unsigned v);
    void FUN_007637f0();
    void FUN_00763880();
};
#pragma code_seg(".text$00763EE0")
bool C76::DoWinProcMessage(int id, unsigned* m)
{
    if (id == m10->Id()) {
        switch (m[0]) {
        case 3:
            switch (m[1]) {
            case 0x287259f6:
                switch (m[2]) {
                case 0x101:
                    return false;
                case 0x102: {
                    Svc76* s = DAT_00b43ccc;
                    void* p = FUN_009133da(0x2c);
                    Msg76* msg = p ? ((Msg76*)p)->FUN_009134d6() : 0;
                    msg->AddRef();
                    msg->S5(kSC4MessageToggleBudgetDialog);
                    msg->S11(0xc92230ee);
                    s->Post(msg);
                    msg->Release();
                    FUN_007637f0();
                    FUN_00763880();
                    return true; }
                case 0x111:
                    FUN_007637f0();
                    FUN_00763880();
                    return true;
                }
                break;
            case 0x887113a3:
                FUN_00763b90(m[2]);
                break;
            }
            break;
        case 0xa2bf8ad5:
            FUN_00763d50();
            break;
        }
    }
    return false;
}
#pragma code_seg()







