struct DeptG12 { __int64 v; char unknown_0x08[0x20]; };
extern DeptG12 DAT_00b0d8d0[7];
struct Fund12 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual __int64 f6();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c();
    virtual __int64 f16(); virtual __int64 f17(); };
struct BudUI12 { char pad_u1[0x14]; Fund12* f; char pad_u2[8]; __int64 m20; char Set(int id, __int64 v); void Update(); };
#pragma code_seg(".text$00763A70")
void BudUI12::Update()
{
    __int64 total = 0;
    for (int i = 0; i < 7; i++)
    {
        total += DAT_00b0d8d0[i].v;
    }
    total += m20;
    __int64 x12 = total * 12;
    Set(0x242, total);
    Set(0x243, x12);
    __int64 v = 0;
    if (f)
    {
        v = f->f16() - total;
    }
    Set(0x244, v);
    __int64 w = 0;
    if (f != 0)
    {
        Fund12* c_40 = f;
        w = c_40->f17() - x12;
    }
    Set(0x245, w);
    __int64 u = 0;
    if (f)
    {
        u = f->f6() + w;
    }
    Set(0x247, u);
}
#pragma code_seg()




