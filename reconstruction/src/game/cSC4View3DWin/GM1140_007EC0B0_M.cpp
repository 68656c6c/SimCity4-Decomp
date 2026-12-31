#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern char DAT_00a80810[];
struct Str712 {
    void *vt;
    char *b, *e, *c;
    int f10;
    __forceinline Str712()
    {
        b = 0; e = 0; c = 0;
        char *n = (char *)RZSTLAlloc(8);
        b = n;
        e = n;
        c = n + 8;
        *n = 0;
        vt = DAT_00a80810;
        f10 = 0;
    }
    __forceinline ~Str712()
    {
        vt = DAT_00a80810;
        if (b != 0)
        {
            RZSTLFree(b);
        }
    }
};
struct Rect712 { int x0, y0, x1, y1; };
struct Tex712 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual void Blit(void *, Rect712 *, char *, int); };
struct Buf712 {
    int f0;
    void *f4;
    char unknown_0x08[0x28];
    Buf712(int, unsigned, unsigned, int, int);
    ~Buf712();
};
struct Img712 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void SetImage(void *);
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void GetRect(char *);
};
struct Txt712 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Get(int, int, int, Str712 *); };
struct LMg712 { V16 V16 V4 V1 V1 virtual Txt712 *Lang(int); };
LMg712 *FUN_00913d7a();
struct Lbl712 { V16 V16 V16 V16 V4 V4 V1 V1 virtual void SetText(Str712 *); };
struct Win712 {
    V16 V16 V1 V1 V1 virtual Lbl712 *Child(unsigned);
    V1 virtual char Find(unsigned, unsigned, Img712 **);
};
struct Sim712 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual int Hour();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual unsigned Minute();
};
extern Sim712 *DAT_00b43dbc;
struct VC712 {
    char pad_u1[0xc];
    Win712 win;
    char p1[0x18c - 0x10];
    Win712 *f18c;
    void Update24HourClockHover_007EA810();
    void Update24HourClock(unsigned hour, int a2);
};
#pragma code_seg(".text$007EC0B0")
void VC712::Update24HourClock(unsigned hour, int a2)
{
    Rect712 r;
    Sim712 *sim = DAT_00b43dbc;
    if (hour >= 24)
    {
        hour = sim->Hour();
    }
    Win712 *w = &win;
    Lbl712 *lbl = w->Child(0x29ee06d8);
    if (lbl != 0)
    {
        Str712 s;
        FUN_00913d7a()->Lang(0)->Get(hour, a2, -1, &s);
        lbl->SetText(&s);
    }
    Img712 *p1 = 0;
    Img712 *p2 = 0;
    if (w->Find(0xe9889775, 0x5386d516, &p2))
    {
        Img712 *t = p1;
        if (t != 0)
        {
            p1 = 0;
            t->Release();
        }
        if (f18c->Find(0x6a64e353, 0xc12cea13, &p1))
        {
            char rc[20];
            p1->GetRect(rc);
            Buf712 b1(0, 0x46a006b0, 0x13d14ca3, 1, 0);
            Buf712 b2(0, 0x46a006b0, 0x13d14ca3, 1, 0);
            int idx = sim->Hour() * 2;
            if (sim->Minute() > 0x1d)
            {
                idx++;
            }
            idx *= 0x25;
            r.x0 = idx;
            r.y0 = 0;
            r.x1 = idx + 0x25;
            r.y1 = 0x25;
            ((Tex712 *)b2.f4)->Blit(b1.f4, &r, rc, 0);
            p1->SetImage(b2.f4);
        }
    }
    Update24HourClockHover_007EA810();
    if (p2 != 0)
    {
        p2->Release();
    }
    if (p1 != 0)
    {
        p1->Release();
    }
}
#pragma code_seg()




