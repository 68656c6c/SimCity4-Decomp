#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int u32;
void Free_6C6D(void*);
extern float g_b49aec_6C6D;
struct Ent_6C6D { char unknown_0x00[0x24]; u32 m24; char unknown_0x28[0xc]; };
struct EntVec_6C6D { Ent_6C6D* b; };
struct IY_6C6D {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual EntVec_6C6D* Ents(); };
struct IOcc_6C6D {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual IY_6C6D* GetY(); };
struct VecU_6C6D { u32* b; u32* e; u32* c; __forceinline VecU_6C6D() { b = 0; e = 0; c = 0; } __forceinline ~VecU_6C6D() { if (b) Free_6C6D(b); } };
struct IL_6C6D {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void List(Ent_6C6D*, VecU_6C6D*); };
struct IZ_6C6D {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void Set(u32); };
struct IF_6C6D {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual IZ_6C6D* Make(u32, cS3DVector3*, u32); };
struct Rand_6C6D { u32 Uniform(u32); };
extern Rand_6C6D g_rand_6C6D;
extern IL_6C6D* g_b43d18_6C6D;
struct C_6C6D { V16 V16 V4 V1 V1 V1 virtual void Place(IOcc_6C6D*, IY_6C6D*, Ent_6C6D*, cS3DVector3*, u32*);
  char unknown_0x04[0x2c]; IF_6C6D* m30;
  IZ_6C6D* Fn(IOcc_6C6D* o, int idx); };
#pragma code_seg(".text$006C6D70")
IZ_6C6D* C_6C6D::Fn(IOcc_6C6D* o, int idx)
{
    if (!o) return 0;
    IY_6C6D* y = o->GetY();
    if (!y) return 0;
    Ent_6C6D* e = &y->Ents()->b[idx];
    cS3DVector3 p;
    p.x = g_b49aec_6C6D; p.y = g_b49aec_6C6D; p.z = g_b49aec_6C6D;
    u32 out;
    Place(o, y, e, &p, &out);
    VecU_6C6D v;
    g_b43d18_6C6D->List(e, &v);
    if (v.b != v.e) {
        u32 k = v.b[g_rand_6C6D.Uniform(v.e - v.b)];
        if (k) {
            IZ_6C6D* z = m30->Make(k, &p, out);
            if (z) { z->Set(e->m24); return z; }
        }
    }
    return 0;
}
#pragma code_seg()



