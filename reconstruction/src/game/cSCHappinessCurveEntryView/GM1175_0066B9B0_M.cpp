//@@block 0066B9B0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void __cdecl FUN_0090cf63(void *p);
void *__cdecl FUN_0090cf54(unsigned n);
extern "C" int __cdecl atoi(const char *);
float __cdecl RZAtofEnglishA(const char *);
struct RZStr {
    void *vt; char *b; char *e; char *c; int m10;
    __forceinline RZStr() { b = 0; e = 0; c = 0; char *p = (char *)FUN_0090cf54(8); b = p; e = p; c = p + 8; *p = 0; vt = (void *)0xa80810; m10 = 0; }
    __forceinline ~RZStr() { vt = (void *)0xa80810; if (b) FUN_0090cf63(b); }
};
struct Txt { virtual char QI(unsigned, void *); virtual int AddRef(); virtual int Release(); V16 V16 V4 V4 V1 V1 virtual void GetText(RZStr *); };
struct CWin { virtual char QI(unsigned, void *); };
struct HCView {
    V16 V16 V1 V1 virtual CWin *GetChild(unsigned);
    V64 V16 V16 V16 V4 V1 V1 virtual void SetVals(int, float); virtual void SetVal2(int);
    char pad_0x4[0x104]; unsigned m108;
    bool doButtonPress(unsigned id);
};
#pragma code_seg(".text$0066B9B0")
bool HCView::doButtonPress(unsigned id)
{
    Txt *t;
    int n;
    n = 0;
    float f = 0;
    RZStr s;
    bool ok = false;
    if (id == 0x26c10a3b)
    {
        CWin *w = GetChild(0x26c10a3e);
        if (w)
        {
            w->QI(0x231a1c57, &t);
            t->GetText(&s);
            t->Release();
            n = atoi(s.b);
            ok = true;
        }
        w = GetChild(0x26c10a3f);
        if (ok)
        {
            if (w)
            {
                w->QI(0x231a1c57, &t);
                t->GetText(&s);
                t->Release();
                f = RZAtofEnglishA(s.b);
            }
            SetVals(n, f);
        }
    }
    else
    {
        if ((id == 0x26c10a3c) && (m108 > 2))
        {
            CWin *w = GetChild(0x26c10a3e);
            if (w)
            {
                w->QI(0x231a1c57, (&t));
                t->GetText(&s);
                t->Release();
                id = (unsigned)(atoi(s.b));
                SetVal2(id);
            }
        }
    }
    return true;
}
#pragma code_seg()



