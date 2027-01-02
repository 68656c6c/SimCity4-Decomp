#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned u32;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Str {
    void *vt; char *b; char *e; char *c; int x;
    __forceinline Str()
    {
        b = 0; e = 0; c = 0;
        char *p = (char *)RZSTLAlloc(8);
        c = p + 8; b = p; e = p; *p = 0;
        vt = (void *)0xa80810; x = 0;
    }
    __forceinline Str(int)
    {
        b = 0; e = 0; c = 0;
        char *p = (char *)RZSTLAlloc(8);
        b = p; e = p; c = p + 8; *p = 0;
        vt = (void *)0xa80810; x = 0;
    }
    __forceinline ~Str() { vt = (void *)0xa80810; if (b) RZSTLFree(b); }
};
struct Key { u32 t, g, i; };
struct Ex {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int Id(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void GetKey(Key *k); };
struct Reg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Add(void (*f)(), int id, int on); };
struct Ar { V64 V16 V16 V4 V4 V4 virtual int Col(int a, int b, int c); };
struct Pic { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void SetCol(int c); };
struct SLBuf {
    int x0; Pic *pic; char unknown_0x08[0x28];
    SLBuf(Key *k, int a, int b);
    ~SLBuf();
};
struct StrV {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void Assign(Str *s); int d[4]; };
struct Item {
    virtual void vfn_0x00(); virtual void AddRef();
        virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
        virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
        virtual void SetOn(int x);
    StrV s1; StrV s2; int x2c; Pic *x30; int x34; int x38; char unknown_0x3c[8];
    Item();
};
void cb_78eac0();
char LoadStr(Str *s, int id, u32 k, Reg *r);
char GetProp(int id, u32 k, Str *s);
void GetU(int id, u32 k, u32 *v);
#pragma code_seg(".text$0078EC90")
Item *CreateCatalogItemFromExemplar(Ex *ex, Ar *ar, int kind, Reg *reg)
{
    int id = ex->Id();
    Str s;
    reg->Add(cb_78eac0, id, 1);
    if (!LoadStr(&s, id, 0x8a416a99, reg)
        && !GetProp(id, 0x899afbad, &s)
        && !GetProp(id, 0x20, &s))
        return 0;
    Str s2(0);
    u32 u = 0x144161ec;
    u32 v = 0xffffffff;
    if (!LoadStr(&s2, id, 0xca416ab5, reg))
        GetProp(id, 0x8a2602a9, &s2);
    GetU(id, 0x8a2602b8, &u);
    GetU(id, 0x8a2602bb, &v);
    reg->Add(cb_78eac0, id, 0);
    Key bk;
    bk.t = 0x856ddbac;
    bk.g = 0x6a386d26;
    bk.i = u;
    SLBuf buf(&bk, 1, 0);
    Pic *pic = buf.pic;
    Key k;
    k.t = 0;
    k.g = 0;
    k.i = 0;
    ex->GetKey(&k);
    Item *it = new Item;
    it->AddRef();
    it->x34 = kind;
    if (v != 0xffffffff)
        it->x38 = v;
    else
        it->x38 = k.i;
    it->s1.Assign(&s);
    it->s2.Assign(&s2);
    if (pic)
    {
        pic->SetCol(ar->Col(0xff, 0, 0xff));
        Pic *old = it->x30;
        if (pic != old)
        {
            pic->AddRef();
            it->x30 = pic;
            if (old) old->Release();
        }
    }
    it->x2c = 0;
    it->SetOn(1);
    return it;
}
#pragma code_seg()





