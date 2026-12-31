#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct AP3Win { V16 V16 V4 V1 virtual bool f37(unsigned int, unsigned int, void**); V16 V16 V1 virtual bool f71(); };
struct AP3Ctl { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool f10(); };
struct AP3Ref { AP3Ctl* p; void** FUN_004f20a0(); };
struct AP3Src { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual AP3Win* f3(); };
struct AP3Src8 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual AP3Win* f5(); };
struct AP3Msg { unsigned int type; unsigned int a; unsigned int id; int val; };
struct AP3Proc { void* vt; AP3Src* m4; AP3Src8* m8;
    bool FUN_004f35f0(unsigned int, AP3Win*, int);
    bool DoWinProcMessage(AP3Win*, AP3Msg*); };
#pragma code_seg(".text$004F4280")
bool AP3Proc::DoWinProcMessage(AP3Win* win, AP3Msg* msg)
{
    if (!win->f71()) return false;
    if (win != m4->f3()) { AP3Src8* s8 = m8; if (!s8 || s8->f5() != win) return false; }
    bool r = false;
    switch (msg->type) {
    case 0x9a1552d2:
        FUN_004f35f0(0x8a550c56, win, msg->val);
        break;
    case 5:
        if (msg->a == 0x1b) FUN_004f35f0(0xea5509e3, win, 0);
        break;
    case 3:
        switch (msg->a) {
        case 0x287259f7:
            switch (msg->id) {
            case 0x8a550c52: case 0x8a550c57: case 0x8a550c58: case 0xea5509e3: case 0xea5509e4:
                break;
            default:
                FUN_004f35f0(msg->id, win, msg->val);
                break;
            }
            break;
        case 0x287259f6:
            switch (msg->id) {
            case 0x8a550c57: case 0x8a550c58: case 0xea5509e3: case 0xea5509e4:
                FUN_004f35f0(msg->id, win, msg->val);
                break;
            }
            break;
        case 0x287259f8:
            if (msg->id == 0x8a550c52 && msg->val == 0) {
                AP3Ref ref; ref.p = 0;
                if (win->f37(0x8a550c52, 0x8810, ref.FUN_004f20a0())) {
                    int on = ref.p->f10() != 0;
                    if (ref.p) { AP3Ctl* t = ref.p; ref.p = 0; t->Release(); }
                    FUN_004f35f0(0x8a550c52, win, on);
                }
                if (ref.p) ref.p->Release();
            }
            break;
        case 0xe8711255:
            FUN_004f35f0(msg->id, win, msg->val);
            break;
        case 0x887113a3:
            if (msg->id == 0x8a550c51 || msg->id == 0x8a550c53) FUN_004f35f0(msg->id, win, msg->val);
            break;
        }
        r = true;
        break;
    }
    return r;
}
#pragma code_seg()






