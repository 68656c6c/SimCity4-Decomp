#include "cS3DVector3.h"
struct Box_49_0049F7C0 { int flag; cS3DVector3 a; };
struct IObj_49_0049F7C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int f18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void GetBox(cS3DVector3*, cS3DVector3*);
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual bool GetPacked(unsigned*); };
struct Row_49_0049F7C0 { unsigned* b; unsigned* e; unsigned* c; };
struct O_49_0049F7C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void f3c_0049F7C0(float, float, int*, int*);
    char unknown_0x04[0x34];
    Row_49_0049F7C0* m38;
    unsigned FUN_0049f7c0(IObj_49_0049F7C0* o, int* px, int* py);
};
#pragma code_seg(".text$0049F7C0")
unsigned O_49_0049F7C0::FUN_0049f7c0(IObj_49_0049F7C0* o, int* px, int* py)
{
    struct { Box_49_0049F7C0 b; cS3DVector3 v2; } L;
    L.b.flag = 0;
    if (o->f18()) {
        unsigned c;
        if (o->GetPacked(&c)) {
            *px = (unsigned char)c;
            *py = (unsigned char)((unsigned short)c >> 8);
        }
        else {

            o->GetBox(&L.b.a, &L.v2);
            if (L.v2.x - L.b.a.x > 1.0f) {
                L.b.a.x += 0.1f;
                L.v2.x -= 0.1f;
            }
            f3c_0049F7C0(L.b.a.x, L.b.a.z, px, py);
        }
    }
    int x = *px;
    int y = *py;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x >= 0xc0)
        x = 0xbf;
    if (y >= 0xc0)
        y = 0xbf;
    return m38[x].b[y];
}
#pragma code_seg()

















