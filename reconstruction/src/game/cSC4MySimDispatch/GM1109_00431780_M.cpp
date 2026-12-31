struct G134Q_00431780 { virtual bool QI(unsigned id, void **out); virtual void AddRef(); virtual void Release(); };
struct G134C_00431780 {
    char unknown_0x00[0x40];
    unsigned f40;
    char unknown_0x44[4];
    unsigned f48;
    static bool Bit(unsigned v, int n) { return ((v >> n) & 1) != 0; }
    char unknown_0x4c[0x10];
    G134Q_00431780 *f5c;
    char unknown_0x60[0xb8];
    void *f118;
    void *F();
};
#pragma code_seg(".text$00431780")
void *G134C_00431780::F()
{
    void *r;
    r = 0;
    unsigned fl = f48;
    if (!Bit(fl, 2) && Bit(fl, 8))
    {
        if (f118)
        {
            r = f118;
        }
        if (f40 == 3 || Bit(fl, 4))
        {
            if (f5c)
            {
                G134Q_00431780 *t = 0;
                G134Q_00431780 * c_74 = f5c;
                if (!c_74->QI(0xc9b6d7d6, (void **)&t))
                {
                    r = f5c;
                }
                if (t)
                {
                    t->Release();
                }
            }
        }
    }
    return r;
}
#pragma code_seg()










