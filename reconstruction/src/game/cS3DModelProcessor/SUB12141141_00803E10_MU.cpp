#include "cS3DVector3.h"
struct M380_00803E10 {
    cS3DVector3 r[3];
    M380_00803E10() {}
    M380_00803E10(const cS3DVector3 &a, const cS3DVector3 &b, const cS3DVector3 &c) { r[0] = a; r[1] = b; r[2] = c; }
    M380_00803E10 &operator=(const M380_00803E10 &o) { r[0] = o.r[0]; r[1] = o.r[1]; r[2] = o.r[2]; return *this; }
    M380_00803E10(const M380_00803E10 &o) { r[0] = o.r[0]; r[1] = o.r[1]; r[2] = o.r[2]; }
    __forceinline M380_00803E10 operator-() const { return M380_00803E10(-r[0], -r[1], -r[2]); }
};
struct Xf80_00803E10 {
    unsigned char cnt, fl;
    M380_00803E10 m;
    cS3DVector3 t;
    float sc;
};
struct Ob80_00803E10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void GetXf(Xf80_00803E10 *); };
struct VB80_00803E10 { char p[8]; char *data; };
struct MeshState80_00803E10 { char pad_0x0[4]; unsigned short flags; };
struct Ms80_00803E10 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual VB80_00803E10 **Mesh(unsigned); virtual void vfn_0x14(); virtual MeshState80_00803E10 *Get(int); };
struct Ld80_00803E10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void Light(int, void *, int, char *, int, M380_00803E10 *); };
struct FV80_00803E10 { unsigned **b, **e, **c; unsigned size() const { return e - b; } unsigned *operator[](unsigned i) const { return b[i]; } };
struct Rng80_00803E10 { cS3DVector3 *b, *e, *c; int size() const { return e - b; } };
unsigned __cdecl GDExpandVertexFormat80_00803E10(int);
struct Proc80_00803E10 {
    Ob80_00803E10 *obj;
    Ms80_00803E10 *ms;
    char p8[0xc - 8];
    FV80_00803E10 fmt;
    char p14[0x24 - 0x18];
    Rng80_00803E10 *nb, *ne;
    void CreateNormals_00803E10();
    void LightModel(Ld80_00803E10 *l, bool flip);
};
#pragma code_seg(".text$00803E10")
void Proc80_00803E10::LightModel(Ld80_00803E10 *l, bool flip)
{
    if (nb == ne)
        CreateNormals_00803E10();
    ms->Get(0)->flags |= 8;
    Xf80_00803E10 xf;
    xf.m.r[0].x = 1.0f; xf.m.r[1].x = 0; xf.m.r[2].x = 0;
    xf.m.r[0].y = 0; xf.m.r[1].y = 1.0f; xf.m.r[2].y = 0;
    xf.m.r[0].z = 0; xf.m.r[1].z = 0; xf.m.r[2].z = 1.0f;
    xf.sc = 1.0f;
    xf.t.x = 0; xf.t.y = 0; xf.t.z = 0;
    xf.fl = 0;
    xf.cnt = 0;
    obj->GetXf(&xf);
    M380_00803E10 r = xf.m;
    if (flip)
        r = -xf.m;
    for (unsigned i = 0; i < fmt.size(); ++i) {
        unsigned *f = fmt[i];
        if (*f == GDExpandVertexFormat80_00803E10(2)) {
            VB80_00803E10 **mesh = ms->Mesh(i);
            l->Light(nb[i].size(), nb[i].b, 12, (*mesh)->data + 12, 24, &r);
        }
    }
}
#pragma code_seg()
