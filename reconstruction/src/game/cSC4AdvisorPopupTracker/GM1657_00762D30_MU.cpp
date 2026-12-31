#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int u32_00762D30;
struct IB_762_00762D30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual bool Has(int); };
struct IA_762_00762D30 { V1 V1 virtual void Release(); V16 V16 V16 V4 V4 V1 virtual bool Get(u32_00762D30, void**); };
struct IWin_762_00762D30 { V64 V16 V16 V16 V1 virtual bool QI(u32_00762D30, void**); };
struct Msg_762_00762D30 { u32_00762D30 type; u32_00762D30 m4; u32_00762D30 m8; };
struct Link_762_00762D30 { char c; __forceinline Link_762_00762D30() { c = 0; } bool DoURL(u32_00762D30, int); };
template<class T> struct Ref_762_00762D30 { T* p; __forceinline Ref_762_00762D30() { p = 0; } __forceinline ~Ref_762_00762D30() { if (p) p->Release(); } };
struct Tracker_762_00762D30 { void EndDialog(IWin_762_00762D30*); };
struct Sub_762_00762D30 { bool DoWinProcMessage(IWin_762_00762D30* w, Msg_762_00762D30* m); };
#pragma code_seg(".text$00762D30")
bool Sub_762_00762D30::DoWinProcMessage(IWin_762_00762D30* w, Msg_762_00762D30* m)
{
    Ref_762_00762D30<IA_762_00762D30> a;
    if (w->QI(0xea9f13c0, (void**)&a.p))
    {
        Ref_762_00762D30<IB_762_00762D30> b;
        if (a.p->Get(0x8a09f5f5, (void**)&b.p) && (!b.p->Has(2) || b.p->Has(8)))
        {
            ((Tracker_762_00762D30*)((char*)this - 4))->EndDialog(w);
            return true;
        }
    }
    switch (m->type)
    {
        case 0xa2bf8ad6:
        return true;
        case 3:
        if (m->m4 != 0x287259f6)
            break;
        ((Tracker_762_00762D30*)((char*)this - 4))->EndDialog(w);
        return true;
        case 0xa2bf8ad5:
        return true;
        case 0xe4a85d91:
        {
            Link_762_00762D30 h;
            u32_00762D30 a_269 = m->m8;
            bool r = !h.DoURL(a_269, 0);
            ((Tracker_762_00762D30*)((char*)this - 4))->EndDialog(w);
            return r;
        }
    }
    return false;
}
#pragma code_seg()

