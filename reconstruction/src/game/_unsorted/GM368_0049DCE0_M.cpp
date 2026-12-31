struct T49B_0049DCE0 { int pad[3]; T49B_0049DCE0 *f; };
struct O49B_0049DCE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual bool S(int a1, int a2, int a3, T49B_0049DCE0 *a4);
    char pad[8]; char flag; char unknown_0x0d[0x27]; T49B_0049DCE0 *t;
    bool Run(int a1, int a2, int a3, T49B_0049DCE0 *a4);
};
#pragma code_seg(".text$0049DCE0")
bool O49B_0049DCE0::Run(int a1, int a2, int a3, T49B_0049DCE0 *a4)
{
    if (flag) {
        t->f = a4;
        return S(a1, a2, a3, t);
    }
    return false;
}
#pragma code_seg()

