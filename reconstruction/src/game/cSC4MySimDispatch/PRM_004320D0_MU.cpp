//@@block 004320D0
// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_004320D0 { T v; W_prmw_004320D0() {} W_prmw_004320D0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_004320D0 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
struct G123_Dsp_004320D0_004320D0 {
    char pad_0xad0[0x34];
    int cnt;
    char pad_0x38[0x48 - 0x38];
    unsigned flags;
    char pad_0xad2[4];
    W_prmw_004320D0<unsigned> f50;
    void Notify_00431A30_004320D0(unsigned id, unsigned a, unsigned b, int c);
    bool Has_004320D0(unsigned m) { return (flags & m) == m; }
    void setStuck();
};
#pragma code_seg(".text$004320D0")
void G123_Dsp_004320D0_004320D0::setStuck()
{
    {
        unsigned f = flags;
        if ((f & 0x12) || f50 == 1 || f50 == 0)
        {
            if (!(*(unsigned char *)&flags & 1))
            {
                flags = (f | 0x2401);
                if (f != (f | 0x2401))
                {
                    Notify_00431A30_004320D0(0x4bb2d020, f, (f | 0x2401), 0);
                    ++cnt;
                }
            }
        }
    }
    unsigned g = flags;
    unsigned h = g | 0x440;
    flags = h;
    if (g != h)
    {
        Notify_00431A30_004320D0(0x4bb2d020, g, h, 0);
        cnt++;
    }
    Notify_00431A30_004320D0(0xeba06c12, 0, 0, 0);
}
#pragma code_seg()
