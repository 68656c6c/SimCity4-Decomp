struct C43_0043FD70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void Draw_0043FD70(int, int, int, int);
    void F();
    char unknown_0x04[0x9c];
    int mode;      // a0
    char unknown_0xa4[0x10];
    int a, b, c, d; // b4..c0
};
#pragma code_seg(".text$0043FD70")
void C43_0043FD70::F()
{
switch (mode) { case 1: Draw_0043FD70(a, b, c, d); break; case 2: Draw_0043FD70(a, b, c, d); break; case 0x11: Draw_0043FD70(a, b, c, d); break; }
}
#pragma code_seg()
