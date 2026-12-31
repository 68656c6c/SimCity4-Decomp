struct T684_00684720 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void c0_00684720(); virtual void c1_00684720(); virtual void c2_00684720();
    virtual void s11_00684720();
    virtual void d12_00684720();
    virtual void s13_00684720(int);
    void m280_00684720(); void m480_00684720(); void m030_00684720();
    bool H(unsigned id);
};
#pragma code_seg(".text$00684720")
bool T684_00684720::H(unsigned id)
{
    bool r = false;
    switch (id)
    {
        case 0xda0adba8:
        m280_00684720();
        return true;
        case 0xda0adbad:
        m480_00684720();
        return true;
        case 0xda0adba9:
        m030_00684720();
        return true;
        case 0xda0adbaa:
        s11_00684720();
        s13_00684720(1);
        r = true;
        break;
    }
    return r;
}
#pragma code_seg()



