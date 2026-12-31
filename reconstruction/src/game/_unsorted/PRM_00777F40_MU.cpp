struct Btn77_00777F40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Set(int on); };
struct Dlg77_00777F40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void S9_00777F40(); virtual void S10_00777F40();
    Btn77_00777F40* FUN_00777eb0_00777F40(unsigned id);
    bool FUN_00777f40(unsigned msg);
};
#pragma code_seg(".text$00777F40")
bool Dlg77_00777F40::FUN_00777f40(unsigned msg)
{
    switch (msg)
    {
        case 0x1001:
        FUN_00777eb0_00777F40(0x1000)->Set(0);
        FUN_00777eb0_00777F40(0x1001)->Set(1);
        return true;
        case 0x1000:
        FUN_00777eb0_00777F40(0x1000)->Set(1);
        FUN_00777eb0_00777F40(0x1001)->Set(0);
        return true;
        default:
        if (!(0x8a5b9959 == msg))
        {
            if (msg != 0xca5b9966)
            {
                return false;
            }
            else
            {
                S9_00777F40();
                return true;
            }
        }
        else
        {
            S10_00777F40();
            return true;
        }
    }
}
#pragma code_seg()
