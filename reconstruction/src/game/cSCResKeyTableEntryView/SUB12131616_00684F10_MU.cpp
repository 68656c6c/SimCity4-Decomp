#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

void RZSTLFree(void *block);

struct RangeV_00684F10 {
    char *a, *b, *c;
    void Range_00407fa0(const char *f, const char *l, void *al);
};

struct Str_00684F10 {
    void *vt;
    RangeV_00684F10 v;
    int x10;
    Str_00684F10 *Ctor_00408480(const char *s);
    __forceinline void Dtor() {
        vt = (void *)0xa80810;
        if (v.a) RZSTLFree(v.a);
    }  };

struct Win {
    V1 V1
    virtual void Release();                     // 2
    virtual Win *S3();                          // 3
    V1
    virtual Win *S5();                          // 5
    V1 V1
    virtual void S8(int c);          // 8
    V1
    virtual void S10(int a);                    // 10
    V1
    virtual void S12(int a);                    // 12
    V1
    virtual void S14_00684F10(Win *c);                   // 14
    V1 V1
    virtual void S17(int c, int i);             // 17
    virtual void S18(int a);                    // 18
    V4 V4 V1 V1 V1
    virtual void S30(int a, int b, int c);      // 30
    V1 V1 V1
    virtual Win *S34(unsigned id);              // 34
    V1 V1 V1 V1 V1 V1
    virtual int W();                            // 41
    virtual int H();                            // 42
    virtual void S43(int a, int b);             // 43
    V4 V4 V1 V1 V1
    virtual void S55(int x, int y, int w, int h); // 55
    virtual void S56(int x, int y);             // 56
    V4 V1 V1 V1
    virtual void S64(unsigned a);               // 64
    virtual void S65(int a, int b, int c);      // 65
    V1 V1
    virtual void S68(int m, int v);             // 68
    V16 V16 V4 V1
    virtual void S106(int c);                   // 106
    V1
    virtual int S108(int r, int g, int b);      // 108
};

struct Wcm_00684F10 {
    V4 V1
    virtual int S5(int a);                      // 5
    V16 V16
    virtual int S38(Str_00684F10 *s);                    // 38
};
Wcm_00684F10 *__stdcall FUN_00913c72_00684F10();

struct Gz_00684F10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
    virtual char S3(unsigned a, unsigned b, Win **out); // 3
};
Gz_00684F10 *__cdecl FUN_0090ddf1_00684F10();

struct CbList_00684F10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void S12(void *fn, void *cb);       // 12
};

struct Cb625_00684F10 { void *owner; Win *list; int e; int _pad_prm[2]; };

struct View625_00684F10 : Win {
    char unknown_0x04[0xd4];
    int colorD8;
    char unknown_0xdc[0x10];
    int fieldEC;
    char unknown_0xf0[0xc];
    CbList_00684F10 *listFC;
    char unknown_0x100[0x14];
    char b114;
    char b115;

    char get_init_flag_0099bc31_00684F10();
    char Init_0099c2c3_00684F10();
    Win *createButton_00675df0_00684F10(int x, int y, int cmd, unsigned a, unsigned b, Str_00684F10 *s);
    Win *createLabel_00675c90_00684F10(int x, int y, Str_00684F10 *s, int font);
    char Init_00684F10();
};

// the full cSCResKeyTableEntryView: Init is an override in the cGZWin subobject at +8
struct B0__00684F10 { virtual void q(); int x; };
struct FullV_00684F10 : B0__00684F10, View625_00684F10 { };
#pragma code_seg(".text$00684F10")
char View625_00684F10::Init_00684F10()
{
    Str_00684F10 str;
    char al;
    Win *iface;
    int font1, font2, tableH, c2;
    int x, y, col1, col2;
    Win *btn;
    Win *w;
    Win *lab;
    int color;
    char r;
    tableH = H() - 5;
    str.v.a = 0;
    str.v.b = 0;
    str.v.c = 0;
    str.v.Range_00407fa0("systemloadsave", "systemloadsave" + 14, &al);
    str.vt = (void *)0xa80810;
    str.x10 = 0;
    {
        Wcm_00684F10 *wa = FUN_00913c72_00684F10();
        Wcm_00684F10 *wb = FUN_00913c72_00684F10();
        font1 = wb->S5(wa->S38(&str));
    }
    font2 = FUN_00913c72_00684F10()->S5(0xc8963c5c);
    if (get_init_flag_0099bc31_00684F10())
    {
        str.Dtor();
        return 1;
    }
    colorD8 = S108(0xce, 0x7d, 0x18);
    S68(0x800, 0);
    S68(0x10000, 1);
    iface = 0;
    if (FUN_0090ddf1_00684F10()->S3(0xc2afa76e, 0xc2afa76f, &iface))
    {
        color = iface->S3()->S108(0, 0, 0);
        c2 = colorD8;
        w = iface->S3();
        w->S55(0, 0, W(), H());
        w->S106(color);
        w->S68(0x800, 0);
        iface->S8((unsigned short)c2);
        iface->S18(0);
        iface->S12(0xf);
        S14_00684F10(w);
        iface->Release();
    }
    x = W();
    y = H() - 5;
    {
        Str_00684F10 t;
        if (!b114)
        {
            btn = createButton_00675df0_00684F10(0, 0, 0x2004, 0x22dec92d, 0xda0adbaa, t.Ctor_00408480("Save Table"));
            t.Dtor();
            x += -5 - btn->W();
            y -= btn->H();
            btn->S56(x, y);
            btn = createButton_00675df0_00684F10(0, 0, 0x2002, 0x22dec92d, 0xda0adba8, t.Ctor_00408480("Add Key"));
            t.Dtor();
            x += -5 - btn->W();
            btn->S56(x, y);
            btn = createButton_00675df0_00684F10(0, 0, 0x200e, 0x22dec92d, 0xda0adbad, t.Ctor_00408480("Edit Selected Key"));
            t.Dtor();
            x += -5 - btn->W();
            btn->S56(x, y);
            btn = createButton_00675df0_00684F10(0, 0, 0x2003, 0x22dec92d, 0xda0adba9, t.Ctor_00408480("Delete Selected Key"));
            t.Dtor();
            x += -5 - btn->W();
            btn->S56(x, y);
            tableH = y - 5;
        }
        col1 = W() / 2;
        col2 = W() / 2;
        lab = createLabel_00675c90_00684F10(5, 0, t.Ctor_00408480("ResKey Table"), font2);
        t.Dtor();
        y = lab->H() + 3;
        createLabel_00675c90_00684F10(5, y, t.Ctor_00408480("Debug Name"), font1);
        t.Dtor();
        lab = createLabel_00675c90_00684F10(col1 + 10, y, t.Ctor_00408480("ResKey"), font1);
        t.Dtor();
    }
    y = y + lab->H() + 3;
    {
        Cb625_00684F10 cb;
        if (FUN_0090ddf1_00684F10()->S3(0xdaa6b9bf, 0xdaa6b9be, &iface))
        {
            iface->S30(2, 1, 0);
            iface->S10(0x100);
            iface->S65(0, 1, col1);
            iface->S65(1, 1, col2);
            w = iface->S5();
            w->S55(5, y, W() - 5, tableH - 0x1e);
            iface->S5()->H();
            iface->S17(S108(0, 0, 0), 0);
            iface->S17(S108(0xf0, 0xf0, 0xf0), 1);
            iface->S17(S108(0xf0, 0xf0, 0xf0), 4);
            iface->S17(S108(0, 0, 0), 5);
            w = iface->S5();
            w->S106(S108(0xf0, 0xf0, 0xf0));
            iface->S5()->S64(0x3a0f0f21);
            if (b114)
            {
                iface->S12(1);
            }
            else
            {
                iface->S10(1);
            }
            cb.owner = static_cast<FullV_00684F10 *>(this);
            cb.list = iface;
            cb.e = fieldEC;
            listFC->S12((void *)0x684dc0, &cb);
            S14_00684F10(iface->S5());
            iface->S43(0, 1);
            iface->Release();
        }
    }
    {
        FullV_00684F10 *f = static_cast<FullV_00684F10 *>(this);
        Win *c = f->S34(0xda0adbaa);
        b115 = 0;
        if (c)
        {
            c->S68(2, 0);
        }
    }
    r = Init_0099c2c3_00684F10();
    str.Dtor();
    return r;
}
#pragma code_seg()
