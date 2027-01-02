struct G70_Res_007012A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual __int64 F28(); virtual __int64 F2c(); };
struct G70_Mgr_007012A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual G70_Res_007012A0* F50(int); };
struct G70_Lot_007012A0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int F0c(int); };
struct G70_G_007012A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void F4c(int, int); };
struct G70_El_007012A0 { char p[0x10]; unsigned f10; char q[0xc]; };
struct G70_In_007012A0 { char p[0x14]; G70_El_007012A0* f14; };
struct G70_Port_007012A0 { int p0; int f4; G70_In_007012A0* f8; G70_Lot_007012A0* GetLot(); };
extern G70_G_007012A0* DAT_00b43da8_007012A0;
struct G70_Dev_007012A0 {
    char p0[0x34]; G70_Mgr_007012A0* m34;
    void UpdateTripCapacity(G70_Port_007012A0* p);
};
#pragma code_seg(".text$007012A0")
void G70_Dev_007012A0::UpdateTripCapacity(G70_Port_007012A0* p)
{
    float ratio = 1.0f;
    G70_Res_007012A0* r = m34->F50(1);
    float cap;
    if (r)
    {
        cap = (float)r->F2c();
        float use = (float)r->F28();
        if (use > 0.0f)
        {
            ratio = cap / use;
        }
    }
    G70_Lot_007012A0* lot = p->GetLot();
    unsigned u = p->f8->f14[p->f4].f10;
    G70_G_007012A0* g = DAT_00b43da8_007012A0;
    g->F4c(lot->F0c(3), (int)(u * ratio));
}
#pragma code_seg()

