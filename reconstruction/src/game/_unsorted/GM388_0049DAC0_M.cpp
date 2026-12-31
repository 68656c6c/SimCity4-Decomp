struct S388i_0049DAC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void V15(int a, int b, int *pb, int *pa);
    void F(int a, int b, unsigned char *oa, unsigned char *ob);
};
#pragma code_seg(".text$0049DAC0")
void S388i_0049DAC0::F(int a, int b, unsigned char *oa, unsigned char *ob)
{
    V15(a, b, &b, &a);
    *oa = (unsigned char)b;
    *ob = (unsigned char)a;
}
#pragma code_seg()

