//@@block 00688E90
#define D1(n) virtual void n();
#define D2(n) D1(n##0) D1(n##1)
#define D4(n) D2(n##0) D2(n##1)
#define D8(n) D4(n##0) D4(n##1)
#define D16(n) D8(n##0) D8(n##1)
#define D32(n) D16(n##0) D16(n##1)
struct Sub { D2(a) D1(b) virtual int cnt3(); virtual unsigned cnt4(); D32(c) D32(d) D16(e) D8(f) D4(g) virtual unsigned char *data(); };
struct Sx { char *b; char *e; char *c; };
struct LS { void *vt; Sx s; int rc; };
struct Tx { char d[20]; void FUN_009166d4(); void FUN_00916661(unsigned char); void FUN_00915eb5(); };
void *__cdecl FUN_0090cf54(unsigned);
void __cdecl FUN_0090cf63(void *);
void __cdecl FUN_00674140(int, void *, void *);
void __cdecl FUN_0066df60(int, int, void *, unsigned, void *, int);
extern char DAT_00a80810[];
#pragma code_seg(".text$00688E90")
struct cSCSint8TextEntryView {
    D32(a) D32(b) D4(c) virtual void v68(int, int);
    char pad_u1[0xd8];
    Sub sub;
    char pad_u2[0x10];
    int f0;
    char pad_u3[8];
    int ffc;
    void FUN_00687960();
    char FUN_0099bc31();
    char FUN_0099c2c3();
    char Init();
};
char cSCSint8TextEntryView::Init() {
    unsigned i = 0;
    LS l;
    l.s.b = 0; l.s.e = 0; l.s.c = 0;
    l.s.b = (char *)FUN_0090cf54(8);
    l.s.c = l.s.b + 8;
    l.s.e = l.s.b;
    *l.s.b = 0;
    l.vt = DAT_00a80810;
    l.rc = 0;
    if (FUN_0099bc31()) {
        char *b = l.s.b;
        l.vt = DAT_00a80810;
        if (b) FUN_0090cf63(b);
        return 1;
    }
    v68(0x800, 0);
    v68(0x10000, 1);
    FUN_00687960();
    char bl = 5;
    Sub *a = &sub;
    if (a->cnt3() == 3) {
        FUN_00674140(ffc, a, &l);
        FUN_0066df60(5, 5, this, 0x5a293904, &l, f0);
    } else {
        {
            for (i = 0; i < a->cnt4(); i++) {
                Tx t;
                t.FUN_009166d4();
                t.FUN_00916661(a->data()[i]);
                FUN_00674140(ffc, &t, &l);
                FUN_0066df60(5, bl, this, 0x5a293904 + i, &l, f0);
                bl += 0x14;
                t.FUN_00915eb5();
            }
        }
        i = 0;
    }
    char res = FUN_0099c2c3();
    char *b = l.s.b;
    l.vt = DAT_00a80810;
    if (b) FUN_0090cf63(b);
    return res;
}
#pragma code_seg()










