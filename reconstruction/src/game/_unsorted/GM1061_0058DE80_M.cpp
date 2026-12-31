struct I58 { virtual bool QI(int iid, void** out); virtual void vfn_0x04(); virtual void Release(); };
struct Q58 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int Make(int a, int b, int c, int d, unsigned e, int f);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int Get(I58* p);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual int Def(); };
#pragma code_seg(".text$0058DE80")
int __cdecl FUN_0058de80(int a1, int a2, int a3, I58* src, unsigned flags, int a6, Q58* q)
{
    if (q == 0) return 0;
    unsigned fl = flags | 1;
    int r = q->Def();
    I58* loc = 0;
    if (src != 0) {
        src->QI(1, (void**)&loc);
        r = q->Get(loc);
    }
    if (r != 0) {
        int res = q->Make(a1, a2, a3, r, fl, a6);
        if (loc) loc->Release();
        return res;
    }
    if (loc) loc->Release();
    return 0;
}
#pragma code_seg()






