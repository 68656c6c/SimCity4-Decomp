typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
void RZSTLFree(void *block);


struct L5650a0 { ~L5650a0(); int x; };
struct L421760 { ~L421760(); int x; };
struct L411f80 { ~L411f80(); int x; };
struct I6d0 { virtual void a(); virtual void b(); virtual void Release(); };
struct Ref6d0 { I6d0 *p; ~Ref6d0() { if (p) p->Release(); } };
struct Buf6d0 { int p; ~Buf6d0() { if (p) RZSTLFree((void *)p); } };
struct A6d0 { virtual void a(); };
struct B6d0 { virtual void b(); };
struct C6d0 { virtual void c(); };
struct X6d0 : A6d0, B6d0, C6d0 {
    char unknown_0x0c[0x10]; L411f80 l1c; L421760 l20; L5650a0 l24; Ref6d0 r28; Buf6d0 b2c;
    ~X6d0() {}
    virtual void a(); virtual void b(); virtual void c();
    X6d0 *DD(unsigned char f);
};
#pragma code_seg(".text$006D09D0")
X6d0 *X6d0::DD(unsigned char f)
{
    this->X6d0::~X6d0();
    if (f & 1)
    {
        operator delete(this);
    }
    return this;
}
#pragma code_seg()





