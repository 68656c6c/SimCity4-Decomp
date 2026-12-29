//@@block 0044E980
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define M(T,o) (*(T*)((char*)this+(o)))
extern "C" unsigned strlen(const char*);
#pragma intrinsic(strlen)
struct Buf_0044E980 { char* b; char* e; char* c; void Append(const char*, const char*, char*); };
struct Str_0044E980 { int* vt; Buf_0044E980 s; int r;
    Str_0044E980& operator+=(const char* g) { char al; s.Append(g, g + strlen(g), &al); return *this; } };
struct If { V16 V16 V16 V1 V1 V1 virtual void fcc(Str_0044E980*); V1 V1 V1 virtual void fdc(Str_0044E980*); V1 V1 V1 virtual void fec(Str_0044E980*); };
extern const char* DAT_00b07ed4_0044E980;
extern int VT_a80810_0044E980;
char* FUN_0090cf54_0044E980(int);
void FUN_0090cf63_0044E980(void*);
bool FUN_00919e96_0044E980(Str_0044E980*);
void FUN_0091152f_0044E980(Str_0044E980*, Str_0044E980*, int);
void FUN_0091234f_0044E980(char*, char*, int);
struct SApp_0044E980 { void Launch(); };
#pragma code_seg(".text$0044E980")
void SApp_0044E980::Launch()
{
    Str_0044E980 s;
    char al;
    s.s.b = 0;
    s.s.e = 0;
    s.s.c = 0;
    char* m = FUN_0090cf54_0044E980(8);
    s.s.b = m;
    s.s.e = m;
    s.s.c = m + 8;
    *m = 0;
    s.vt = &VT_a80810_0044E980;
    s.r = 0;
    If* i = &M(If,0xc);
    i->fec(&s);
    s += DAT_00b07ed4_0044E980;
    if (FUN_00919e96_0044E980(&s))
    {
        FUN_0091152f_0044E980(&s, &s, -1);
        FUN_0091234f_0044E980(s.s.b, s.s.b, 0);
    }
    else
    {
        i->fdc(&s);
        s += DAT_00b07ed4_0044E980;
        if (FUN_00919e96_0044E980(&s))
        {
            FUN_0091152f_0044E980(&s, &s, -1);
            FUN_0091234f_0044E980(s.s.b, s.s.b, 0);
        }
        else
        {
            i->fcc(&s);
            s += DAT_00b07ed4_0044E980;
            if (FUN_00919e96_0044E980(&s))
            {
                FUN_0091152f_0044E980(&s, &s, -1);
                FUN_0091234f_0044E980(s.s.b, s.s.b, 0);
            }
        }
    }
    s.vt = &VT_a80810_0044E980;
    if (s.s.b)
    {
        FUN_0090cf63_0044E980(s.s.b);
    }
}
#pragma code_seg()












