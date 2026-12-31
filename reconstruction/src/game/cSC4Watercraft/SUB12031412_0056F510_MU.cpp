// NM 0056F510 watercraft SetPath: draft bugs fixed (GetPos wrote a temp instead of a; dx/dy/dz order; sqrt compare form) -> size 344=orig; only stack layout differs (orig cell c lowest at esp+0xc, ours highest); declaration order/scope/element-type variants no change
#include "cS3DVector3.h"

#undef VP_
#undef VP
#undef V1
#undef V4
#undef V16
#undef V64
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#pragma intrinsic(sqrt)
void RZSTLFree(void *block);
struct VU56_0056F510 {
    unsigned char *b, *e, *c;
    VU56_0056F510 &operator=(const VU56_0056F510 &);
    __forceinline ~VU56_0056F510() { if (b) RZSTLFree(b); }
};
struct Ce56_0056F510 { short x, z; int _pad_prm[2]; };
struct Rd56_0056F510 { char pad_u1[0x18]; int SetData(VU56_0056F510 *); char GetNext(Ce56_0056F510 *); };
struct Ob56_0056F510 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3 *); };
struct Ter56_0056F510 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual float H(); };
struct App56_0056F510 { V64 V16 V16 V1 virtual void CellToWorld(int, int, float *, float *); };
extern Ter56_0056F510 *DAT_00b43cf4_0056F510;
extern App56_0056F510 *DAT_00b43cec_0056F510;
extern float DAT_00b22a80_0056F510;
struct Wc56_0056F510 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual float Range(); char pad_u2[0x314]; Ob56_0056F510 *obj; VU56_0056F510 data; Rd56_0056F510 rd; char flag; };
#pragma code_seg(".text$0056F510")
#define HEAD void __fastcall FUN_0056f510(Wc56_0056F510 *s, int, VU56_0056F510 v, Ob56_0056F510 *obj) \
{ \
    Ob56_0056F510 *old = s->obj; \
    if (obj != old) { if (obj) obj->AddRef(); s->obj = obj; if (old) old->Release(); } \
    s->flag = 1; \
    s->data = v; \
    s->rd.SetData(&s->data); \
    float lim = s->Range() * 3.0f;
#define LOOPBODY \
        a.x = DAT_00b22a80_0056F510; a.y = DAT_00b22a80_0056F510; a.z = DAT_00b22a80_0056F510; \
        b.y = DAT_00b43cf4_0056F510->H(); b.x = 0; b.z = 0; \
        s->obj->GetPos(&a); \
        DAT_00b43cec_0056F510->CellToWorld(c.x, c.z, &b.x, &b.z); \
        float dx = b.x - a.x; float dy = b.y - a.y; float dz = b.z - a.z; \
        if ((float)sqrt(dz * dz + dy * dy + dx * dx) > lim) break;
HEAD
    while (s->obj) {
        struct { cS3DVector3 b; cS3DVector3 a; } L;
        Ce56_0056F510 c;
        if (!s->rd.GetNext(&c)) break;
        cS3DVector3 &a = L.a; cS3DVector3 &b = L.b;
        LOOPBODY
    }
}
