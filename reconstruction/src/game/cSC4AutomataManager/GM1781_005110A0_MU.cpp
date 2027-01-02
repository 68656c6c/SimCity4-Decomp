#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct R51_005110A0 { virtual void a0_005110A0(); virtual void a1_005110A0(); virtual void Release(); };
struct N51_005110A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Reg(void *p, unsigned id); };
struct MN51_005110A0 { int c; MN51_005110A0 *p; MN51_005110A0 *l; MN51_005110A0 *r; };
struct M51_005110A0 {
    MN51_005110A0 *hdr; unsigned cnt;
    void Erase(MN51_005110A0 *n);   // 0x50f1e0
    void clear() { if (cnt) { Erase(hdr->p); hdr->l = hdr; hdr->p = 0; hdr->r = hdr; cnt = 0; } }
};
struct E51_005110A0 { char p[0x30]; R51_005110A0 *r; char q[0x6c - 0x34]; };
extern N51_005110A0 *DAT_00b43cac_005110A0;
extern N51_005110A0 *DAT_00b43ccc_005110A0;
N51_005110A0 *__cdecl FUN_00602600_005110A0();
struct C51_005110A0 {
    V16 V16 V4 V4 virtual void s40_005110A0(); V4 virtual void s45_005110A0();
    char pad_u1[0x30]; bool m34; char pad_0x35[0xa18 - 0x35];
    E51_005110A0 *vb, *ve; char pad_u2[4]; M51_005110A0 m; char pad_0xa2c[0xa7c - 0xa2c];
    R51_005110A0 *ma7c, *ma80, *ma84;
    bool Shutdown();
};
#pragma code_seg(".text$005110A0")
bool C51_005110A0::Shutdown()
{
    if (m34) {
        s45_005110A0();
        if (ma84) { ma84->Release(); ma84 = 0; }
        if (ma80) { ma80->Release(); ma80 = 0; }
        if (ma7c) { ma7c->Release(); ma7c = 0; }
        if (DAT_00b43cac_005110A0)
            DAT_00b43cac_005110A0->Reg((char *)this + 4, 0);
        N51_005110A0 *n = FUN_00602600_005110A0();
        if (n)
            n->Reg((char *)this + 0xc, 0xff);
        N51_005110A0 *s = DAT_00b43ccc_005110A0;
        if (s) {
            void *p = (char *)this + 0xc;
            s->Reg(p, kSC4MessageViewZRChange3);
            s->Reg(p, kSC4MessageViewTChange3);
            s->Reg(p, kSC4MessagePreViewFilterChange);
            s->Reg(p, kSC4MessagePostCityInit);
            s->Reg(p, kSC4MessagePreCityShutdown);
            s->Reg(p, kSC4MessageInsertOccupant);
            s->Reg(p, kSC4MessageRemoveOccupant);
            s->Reg(p, kSC4MessageBuildingCompletionChange);
            s->Reg(p, kSC4MessageSimEmergencyPauseChange);
            s->Reg(p, kSC4MessageRemoveAutomataController);
            s->Reg(p, 0xc9f775bb);
            s->Reg(p, kSC4MessageMouseScrollBegin);
            s->Reg(p, kSC4MessageMouseScrollEnd);
            s->Reg(p, kSC4MessageOccupantGroupChanged);
        }
        m.clear();
        for (E51_005110A0 *e = vb; e != ve; ++e) {
            if (e->r) { e->r->Release(); e->r = 0; }
        }
        s40_005110A0();
        m34 = false;
    }
    return true;
}
#pragma code_seg()
