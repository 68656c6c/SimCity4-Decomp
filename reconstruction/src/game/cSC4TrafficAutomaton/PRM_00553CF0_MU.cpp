#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern void* PTR_FUN_00a80810_00553CF0;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
void FUN_0090f574_00553CF0(void* s, const char* f, ...);
struct Str553_00553CF0
{
    void* vt; char* b; char* e; char* c; int r;
    __forceinline Str553_00553CF0() { b = 0; e = 0; c = 0; char* p = (char*)RZSTLAlloc(8); b = p; e = p; c = p + 8; *p = 0; vt = &PTR_FUN_00a80810_00553CF0; r = 0; }
    __forceinline ~Str553_00553CF0() { char* p = b; vt = &PTR_FUN_00a80810_00553CF0; if (p) RZSTLFree(p); }
    const char* FUN_009d7e63();
};
struct Nm553_00553CF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual const char* Name(); };
struct Auto553_00553CF0
{
    V64 V64 V16 V4 V4 V1 virtual unsigned char Layer_00553CF0();
    char pad_u1[0x1e0];
    int m1e4;
    char pad_0x1e8[0x1f4 - 0x1e8];
    unsigned char b1f4, b1f5;
    char pad_0x1f6[0x22c - 0x1f6];
    unsigned char* r22c;
    char pad_0x230[0x23c - 0x230];
    unsigned char* r23c;
    bool HasRoute_00553CF0() { return r23c != r22c; }
    Nm553_00553CF0* FUN_0050f0a0_00553CF0();
    const char* GetDebugExtraText();
};
#pragma code_seg(".text$00553CF0")
const char* Auto553_00553CF0::GetDebugExtraText()
{
    static Str553_00553CF0 out;
    Str553_00553CF0 s1;
    unsigned char* e = r23c;
    if (e != r22c)
    {
        FUN_0090f574_00553CF0(&s1, "route: %d, %d", r22c[0], r22c[1]);
    }
    {
        Str553_00553CF0 s2;
        FUN_0090f574_00553CF0(&s2, "edge: %d-%d", b1f5, b1f4);
        Nm553_00553CF0* nm = FUN_0050f0a0_00553CF0();
        int life = m1e4;
        FUN_0090f574_00553CF0(&out, "layer: %d  lifespan: %d  %s %s %s", life, Layer_00553CF0(), s2.FUN_009d7e63(), s1.FUN_009d7e63(), nm->Name());
    }
    return (const char*)&out;
}
#pragma code_seg()
