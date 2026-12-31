// 007C2400: repeated (float)rc[i] and -z expressions (cl CSE spills to dead param slots) + thiscall
struct DCq_007C2400 {
    void FUN_007d3ef0(int, int);
    void FUN_007d2760(int);
    void FUN_007d27b0(int);
    void FUN_007d28a0(int);
    void FUN_007d2800(int);
    void FUN_007d4070(int, int);
    void FUN_007d2990(int, int, int, void*);
};
struct Vtxq_007C2400 { float x, y, z, u, v; };
struct Objq_007C2400 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual void f25_007C2400();
    char unknown_0x04[0x118 - 4 * 0 - 0];
    DCq_007C2400* dc;
    void DrawTexturedViewportRectangle(int *rc, int tex, float z, int mask, int tflag);
};
#pragma code_seg(".text$007C2400")
void Objq_007C2400::DrawTexturedViewportRectangle(int *rc, int tex, float z, int mask, int tflag)
{
    Vtxq_007C2400 v[4];
    v[0].x = (float)rc[0];
    v[0].y = (float)rc[1];
    v[0].z = -z;
    v[0].u = 0;
    v[0].v = 0;
    v[1].x = (float)rc[0];
    v[1].y = (float)rc[3];
    v[1].z = -z;
    v[1].u = 0;
    v[1].v = 1.0f;
    v[2].x = (float)rc[2];
    v[2].y = (float)rc[1];
    v[2].z = -z;
    v[2].u = 1.0f;
    v[2].v = 0;
    v[3].x = (float)rc[2];
    v[3].y = (float)rc[3];
    v[3].z = -z;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    dc->FUN_007d3ef0(tflag, 0);
    dc->FUN_007d2760(tflag);
    dc->FUN_007d27b0(1);
    dc->FUN_007d28a0(3);
    dc->FUN_007d2800(mask);
    dc->FUN_007d4070(tex, 0);
    f25_007C2400();
    dc->FUN_007d2990(1, 2, 4, v);
}
#pragma code_seg()
