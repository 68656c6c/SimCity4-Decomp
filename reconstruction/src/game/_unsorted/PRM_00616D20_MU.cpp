#include <string.h>
template <class T> struct W_prmw_00616D20 { T v; W_prmw_00616D20() {} W_prmw_00616D20(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00616D20 &operator=(T x) { v = x; return *this; } };
struct Buf_00616D20 { char *p; void Alloc(int n, char *t); };
struct S20 { int a[8]; char *b; char *e; W_prmw_00616D20<int> c; int s[3]; int F(Buf_00616D20 *out, int *o); };
#pragma code_seg(".text$00616D20")
int S20::F(Buf_00616D20 *out, int *o)
{
    int x1;
    int n = (e - b) / 20;
    {
        char t = 0;
        out->Alloc((n * 20), &t);
    }
    memcpy(out->p, b, n * 20);
    {
        int x0 = s[0];
        s[0] = o[0];
        int * c_344 = o;
        int * c_342 = c_344;
        c_342[0] = x0;
    }
    {
        x1 = s[1];
        s[1] = o[1];
        o[1] = x1;
    }
    int x2 = s[2];
    int * c_211 = o;
    int * c_146 = c_211;
    s[2] = c_146[2];
    c_146[2] = x2;
    return n;
}
#pragma code_seg()
