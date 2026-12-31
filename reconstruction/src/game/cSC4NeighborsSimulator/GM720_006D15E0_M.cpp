#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern void* PTR_FUN_00a80810[];
struct ZS {
    void* vt; char* b; char* e; char* c; int x;
    __forceinline ZS() {
        b = 0; e = 0; c = 0;
        char* p = (char*)RZSTLAlloc(8);
        b = p; e = p; c = p + 8; *p = 0;
        vt = PTR_FUN_00a80810; x = 0;
    }
    __forceinline ~ZS() { vt = PTR_FUN_00a80810; if (b) RZSTLFree(b); }
};
struct SLStr {
    void* vt; char* b; char* e; char* c; int pad[4];
    void FUN_00603580(unsigned, unsigned, int);
    const char* FUN_009d7e63();
    __forceinline ~SLStr() { vt = PTR_FUN_00a80810; if (b) RZSTLFree(b); }
};
extern "C" int FUN_0090f574(void*, const char*, ...);
extern "C" char GenericConfirmationDialog_0078DFF0(SLStr*, ZS*, int, int);
struct Neigh { V16 V16 V1 virtual void f33(SLStr*); V4 V4 V1 virtual char f43(); };
struct NSim {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual char f10(int, int, int);
    virtual void vfn_0x2c(); virtual Neigh* f12(int, int);
    char RequestCreateConnection(int a, int b, int c, int d);
};
#pragma code_seg(".text$006D15E0")
char NSim::RequestCreateConnection(int a, int b, int c, int d)
{
    if (!f10(a, b, c)) {
        SLStr s1, s2, s3;
        s1.FUN_00603580(0x6a231eaa, 0xaa8e151b, 1);
        s2.FUN_00603580(0x6a231eaa, 0xa8e152d, 1);
        s3.FUN_00603580(0x6a231eaa, 0xa8e15f9, 1);
        ZS msg;
        Neigh* n = f12(b, c);
        if (n != 0 && n->f43())
            n->f33(&s3);
        const char* arg = s3.FUN_009d7e63();
        FUN_0090f574(&msg, s2.FUN_009d7e63(), arg);
        if (GenericConfirmationDialog_0078DFF0(&s1, &msg, 0, 0))
            return 1;
    }
    return 0;
}
#pragma code_seg()
