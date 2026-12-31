struct Mgr_472AB0_00472AB0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual int Get(int id) = 0; };
struct Own_472AB0_00472AB0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0;
    virtual void Set(int p) = 0; };
struct Obj_472AB0_00472AB0 { char unknown_0x00[0x38]; float rx; char unknown_0x3c[8]; float ry; };
extern Mgr_472AB0_00472AB0 *g_mgr_472AB0_00472AB0; // 0xB43D80
struct S_472AB0_00472AB0 {
    char unknown_0x00[0x34];
    int id;
    int pad38;
    float x, y, z;
    char unknown_0x48[8];
    Obj_472AB0_00472AB0 *obj;
    void GetBox(float *lo, float *hi);
};
#pragma code_seg(".text$00472AB0")
void S_472AB0_00472AB0::GetBox(float *lo, float *hi)
{
    if (obj == 0)
        ((Own_472AB0_00472AB0 *)((char *)this - 4))->Set(g_mgr_472AB0_00472AB0->Get(id));
    float r = 1.0f;
    float h = 1.0f;
    if (obj != 0) {
        r = obj->rx;
        h = obj->ry;
    }
    lo[0] = x - r;
    lo[1] = y;
    lo[2] = z - r;
    hi[0] = r + x;
    hi[1] = h + y;
    hi[2] = r + z;
}
#pragma code_seg()
