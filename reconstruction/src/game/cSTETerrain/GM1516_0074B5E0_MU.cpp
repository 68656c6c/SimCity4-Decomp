//@@block 0074B5E0
struct G220_I_0074B5E0_0074B5E0 { virtual void d0_0074B5E0(); virtual void d1_0074B5E0(); virtual void d2_0074B5E0(); virtual void d3_0074B5E0(); virtual void d4_0074B5E0(); virtual void d5_0074B5E0(); virtual void d6_0074B5E0(); virtual void d7_0074B5E0(); virtual void d8_0074B5E0();
    virtual int Fill(int a, unsigned *n); };
struct G220_J_0074B5E0_0074B5E0 { virtual void d0_0074B5E0(); virtual void d1_0074B5E0(); virtual void d2_0074B5E0(); virtual void d3_0074B5E0(); virtual void d4_0074B5E0(); virtual void d5_0074B5E0(); virtual void d6_0074B5E0();
    virtual char *Item(int id); };
void *FUN_009eeb70_0074B5E0(void *, const void *, unsigned);
struct G220_V_0074B5E0_0074B5E0 { int *b; int *e; void *c;
    void Fill(unsigned n, const int &v);
    __forceinline void erase(int *pos) {
        int *src = pos + 1;
        if (e != src)
            FUN_009eeb70_0074B5E0(pos, src, (char *)e - (char *)src);
        --e;
    }
};
struct G220_T_0074B5E0_0074B5E0 {
    char pad_0xad[0x104];
    G220_I_0074B5E0_0074B5E0 *svc; unsigned cnt; G220_V_0074B5E0_0074B5E0 vec;
    void F();
};
#pragma code_seg(".text$0074B5E0")
void G220_T_0074B5E0_0074B5E0::F()
{
    if (cnt == 0)
    {
        cnt = svc->Fill(0, &cnt);
        vec.Fill(cnt, 0);
        svc->Fill((int)vec.b, &cnt);
        for (unsigned i = 0; i < cnt; )
        {
            char fl = ((G220_J_0074B5E0_0074B5E0*)svc)->Item(vec.b[i])[0x16c];
            if (!(fl & 1) && (fl & 2))
                i++;
            else
            {
                vec.erase(vec.b + i);
                cnt--;
            }
        }
    }
}
#pragma code_seg()




