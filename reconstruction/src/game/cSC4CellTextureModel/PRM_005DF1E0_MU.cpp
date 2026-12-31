template <class T> struct W_prmw_005DF1E0 { T v; W_prmw_005DF1E0() {} W_prmw_005DF1E0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_005DF1E0 &operator=(T x) { v = x; return *this; } };
struct S { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void M10(unsigned char v); virtual void M14(unsigned char v); virtual void vfn_0x18(); virtual void M1c(int v);
    virtual void vfn_0x20();
    virtual void M24(int v);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual unsigned char M48(); };
struct El_005DF1E0 { W_prmw_005DF1E0<int> a; unsigned char b4, b5, b6, b7, b8, b9, ba, bb, bc, bd; char unknown_0x0e[2]; };
struct T {
    char unknown_0x00[0x30]; char s30[12]; char s3c[12]; unsigned char f48; char pad_0x49[3]; El_005DF1E0 *f4c; El_005DF1E0 *f50;
    char Q_005e8cd0_005DF1E0(S *s);
    bool Write(S *s);
};
void __cdecl FUN_005da580_005DF1E0(S *s, void *o);
#pragma code_seg(".text$005DF1E0")
bool T::Write(S *s)
{
    {
        int n;
        s->M1c(2);
        if (Q_005e8cd0_005DF1E0(s))
        {
            FUN_005da580_005DF1E0(s, s30);
            {
                FUN_005da580_005DF1E0(s, s3c);
                s->M10(f48);
                {
                    s->M24(f50 - f4c);
                    n = (*(El_005DF1E0 * *)&f50) - f4c;
                    if (0 < n)
                    {
                        int off = 0;
                        {
                            int k_45 = n;
                            do
                            {
                                {
                                    El_005DF1E0 *e = (El_005DF1E0 *)((char *)f4c + off);
                                    s->M24(e->a);
                                    s->M14(e->b4);
                                    {
                                        S * c_827;
                                        c_827 = s;
                                        c_827->M14(e->b5);
                                        c_827->M14(e->b6);
                                        c_827->M14(e->b7);
                                        c_827->M14(e->b8);
                                        c_827->M14(e->b9);
                                        c_827->M14(e->ba);
                                        c_827->M14(e->bb);
                                        c_827->M14(e->bc);
                                        c_827->M14(e->bd);
                                    }
                                }
                                off += 0x10;
                            }
                            while (--k_45);
                        }
                    }
                }
            }
        }
    }
    return !s->M48();
}
#pragma code_seg()
