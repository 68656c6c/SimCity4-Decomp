struct Lot10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void s22(char*, char*); virtual int s23(); virtual void s24(int);
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual bool s28();
    virtual void vfn_0x74();
    virtual void s30(); };
struct Dev10 { char pad_u1[0x5d]; bool b5d; void F(Lot10* lot); };
#pragma code_seg(".text$006C4910")
void Dev10::F(Lot10* lot)
{
    int o = lot->s23();
    char c1, c2;
    lot->s22(&c1, &c2);
    bool eq = c1 == c2;
    for (int i = 1; i < 4; i++)
    {
        if (eq || i % 2 == 0)
        {
            int r = (o + i) % 4;
            lot->s24(r);
            lot->s30();
            lot->s24(o);
            if (lot->s28())
            {
                lot->s24(r);
                lot->s30();
                b5d = 1;
                return;
            }
        }
    }
}
#pragma code_seg()





