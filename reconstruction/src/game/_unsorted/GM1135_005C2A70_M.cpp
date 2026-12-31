void* RzAlloc(unsigned n);
void RzFree(void* p);
extern void* VT_00a80810[];
extern "C" int isalnum(int c);
extern "C" int atexit(void (*f)());
char* FUN_0044a4b0(char* b, char* e, int tag, char* c);
void FUN_00a7ba10();
struct RBody { char* b; char* e; char* cap; void Grow(unsigned n); void AddHex(unsigned c); };
struct RStr {
    void** vt;
    char* b;
    char* e;
    char* cap;
    int flag;
    __forceinline RStr() {
        b = 0;
        e = 0;
        cap = 0;
        char* p = (char*)RzAlloc(8);
        b = p;
        e = p;
        cap = p + 8;
        *p = 0;
        vt = VT_00a80810;
        flag = 0;
    }
    __forceinline ~RStr() {
        vt = VT_00a80810;
        if (b)
            RzFree(b);
    }
    void Init(const char* s);
    void Copy(const RStr* o);
    void Grow(unsigned n);
    void AddHex(unsigned c);
    __forceinline void Push(char c) {
        if (e + 1 == cap) {
            unsigned sz = e - b;
            unsigned one = 1;
            unsigned two = sz;
            const unsigned* m = &one;
            if (sz >= 1)
                m = &two;
            ((RBody*)&b)->Grow(*m + sz);
        }
        e[1] = 0;
        *e = c;
        ++e;
    }
};
extern unsigned DAT_00b22f14;
extern RStr DAT_00b22f00;
struct Sink {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void Set(RStr* s); };
struct Filter {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned Len();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual unsigned Scan(char* c, int a, int b); };
struct UrlEnc { char Encode(const RStr* in, Sink* out, Filter* filt); };
#pragma code_seg(".text$005C2A70")
char UrlEnc::Encode(const RStr* in, Sink* out, Filter* filt)
{
    RStr a;
    RStr s;
    if (!(*(char*)&DAT_00b22f14 & 1))
    {
        DAT_00b22f14 |= 1;
        DAT_00b22f00.Init("$-_.+!*(),");
        atexit(FUN_00a7ba10);
    }
    s.Copy(in);
    int i = 0;
    int len = s.e - s.b;
    if (0 < len)
    {
        do
        {
            char c = s.b[i];
            if (isalnum(c) == 0)
            {
                char* last = DAT_00b22f00.e;
                char* first = DAT_00b22f00.b;
                unsigned n = last - first;
                unsigned pos;
                char* r;
                if (n != 0 && (r = FUN_0044a4b0(first, last, *(int*)&c, &c)) != last)
                {
                    pos = r - first;
                }
                else
                {
                    pos = (unsigned)-1;
                }
                if (pos >= n)
                {
                    unsigned v;
                    Filter* c_11 = *(Filter* volatile*)&filt;
                    if (!c_11 || ((v = c_11->Scan(&c, 0, 1)), v >= c_11->Len()))
                    {
                        a.Push('%');
                        unsigned h = c / 16 + 0x30;
                        if (h > 0x39)
                        {
                            h += 7;
                        }
                        ((RBody*)&a.b)->AddHex(h);
                        h = c % 16 + 0x30;
                        if (h > 0x39)
                        {
                            h += 7;
                        }
                        ((RBody*)&a.b)->AddHex(h);
                        goto next;
                    }
                }
            }
            a.Push(s.b[i]);
            next:
            ;
        }
        while (++i < len);
    }
    out->Set(&a);
    return 1;
}
#pragma code_seg()



