struct O4600 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual __int64 g6();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual __int64 g14(); virtual __int64 g15(); };
struct G4600 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual __int64 g23(); };
extern G4600* DAT_00b43d90;
#pragma pack(push, 4)
struct C4600 {
    char unknown_0x00[0x18]; O4600* p18; int pad1c; __int64 a20; __int64 a28; int z[12];
    void Init(int); void Set(int, __int64); void Fin(); void Run();
};
#pragma pack(pop)
#pragma code_seg(".text$00764600")
void C4600::Run()
{
    a20 = 0; a28 = 0;
    z[0] = 0; z[1] = 0; z[2] = 0; z[3] = 0; z[4] = 0; z[5] = 0;
    z[6] = 0; z[7] = 0; z[8] = 0; z[9] = 0; z[10] = 0; z[11] = 0;
    Init(1);
    Init(4);
    Init(10);
    if (p18) {
        Set(0x38, p18->g6());
        Set(0x34, p18->g14());
        Set(0x35, p18->g15());
    } else {
        Set(0x38, 0);
        Set(0x34, 0);
        Set(0x35, 0);
    }
    if (DAT_00b43d90) {
        a20 = DAT_00b43d90->g23();
        a28 = a20 * 12;
    }
    Set(0x21, a20);
    Set(0x22, a28);
    Fin();
}
#pragma code_seg()
