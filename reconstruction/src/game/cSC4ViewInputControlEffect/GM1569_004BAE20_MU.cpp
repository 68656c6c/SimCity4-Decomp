

struct IObj_4BAE20_004BAE20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void F0c(int); virtual void F10(int); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void F20(void*);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void F30(int, unsigned*, int);
};
struct TS_004BAE20_004BAE20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void F78_004BAE20(bool);
    char pad_0x4[0x28 - 4]; bool active; bool dragging; bool f2a; char pad_0x2b[0x38 - 0x2b]; int m38[22];
    IObj_4BAE20_004BAE20* m90; IObj_4BAE20_004BAE20* m94; int m98; IObj_4BAE20_004BAE20* m9c; IObj_4BAE20_004BAE20* ma0;
    void ReleaseCapture_004BAE20();
    bool OnMouseUpL(int x, int z, unsigned flags);
};
#pragma code_seg(".text$004BAE20")
bool TS_004BAE20_004BAE20::OnMouseUpL(int x, int z, unsigned flags)
{
    if (!active)
    {
        return false;
    }
    bool b = ((flags >> 1) & 1) != 0;
    dragging = false;
    if (m9c)
    {
        m9c->F10(0);
    }
    if (ma0)
    {
        ma0->F20(m38);
        ma0->F0c(0);
    }
    if (m94)
    {
        flags = 0;
        m94->F30(0xb, &flags, 1);
    }
    if (m90)
    {
        flags = 0;
        m90->F30(0xb, &flags, 1);
    }
    if (m94)
    {
        if (f2a)
        {
            F78_004BAE20(true);
        }
        else
        if (b)
        {
            F78_004BAE20(false);
        }
    }
    ReleaseCapture_004BAE20();
    active = false;
    return true;
}
#pragma code_seg()


