#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct I0_0066A7C0 { virtual char QI(unsigned, void**); virtual void AddRef(); virtual void Release(); };
struct Nm_0066A7C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual char GetName(void*, void*); };
struct RM_0066A7C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual char Get(unsigned, I0_0066A7C0**); };
struct P { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void SetText(void*); };
struct Win { V16 V16 V4 V1 virtual char Find(unsigned, unsigned, P**); };
struct Own_0066A7C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Win* GetWin(); };
extern RM_0066A7C0* DAT_00b43ca8_0066A7C0;
extern void* PTR_00a80810_0066A7C0[];
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
void FUN_0090f574_0066A7C0(void*, const char*, ...);
struct Str_0066A7C0 { void** vt; char* b; char* e; char* c; int x; };
struct View_0066A7C0 { char pad_0x0[0x4]; Own_0066A7C0* f_0x4; char pad_0x8[0xe8]; unsigned f_0xf0; unsigned f_0xf4; unsigned f_0xf8;  void showFileName(); };
#pragma code_seg(".text$0066A7C0")
void View_0066A7C0::showFileName()
{
    Str_0066A7C0 str;
    str.b = 0;
    str.e = 0;
    str.c = 0;
    char* p = (char*)RZSTLAlloc(8);
    str.b = p;
    str.e = p;
    str.c = p + 8;
    *p = 0;
    str.vt = PTR_00a80810_0066A7C0;
    str.x = 0;
    I0_0066A7C0* res = 0;
    if (DAT_00b43ca8_0066A7C0->Get(f_0xf4, &res))
    {
        {
            Nm_0066A7C0* nm = 0;
            if (res->QI(0x856c8cf7, (void**)&nm))
            {
                char* buf = (char*)RZSTLAlloc(8);
                *buf = 0;
                {
                    unsigned* key = (unsigned*)((char*)this + 0xf0);
                    if (nm->GetName(key, &str))
                    {
                        nm->Release();
                    }
                    else
                    {
                        FUN_0090f574_0066A7C0(&str, "Missing Res Key: G:%08X T:%08X I:%08X", f_0xf4, *key, f_0xf8);
                    }
                    RZSTLFree(buf);
                }
            }
            else
            {
                FUN_0090f574_0066A7C0(&str, "G:%08X T:%08X I:%08X", f_0xf4, f_0xf0, f_0xf8);
            }
        }
        res->Release();
        P* pp = 0;
        if (f_0x4->GetWin()->Find(0x90f3852, 0x212cdc1f, &pp))
        {
            pp->SetText(&str);
            pp->Release();
        }
    }
    str.vt = PTR_00a80810_0066A7C0;
    if (str.b)
    {
        RZSTLFree(str.b);
    }
}
#pragma code_seg()
