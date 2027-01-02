struct E111_005DF310_005DF310 { char pad_u1[4]; unsigned char a; unsigned char b; char pad_u2[5]; unsigned char f; char pad_u3[4]; };
struct C111_005DF310_005DF310 {
    char unknown_0x00[0x54]; E111_005DF310_005DF310 *beg; E111_005DF310_005DF310 *end;
    bool IsCellCovered(unsigned x, unsigned y, bool *out);
};
#pragma code_seg(".text$005DF310")
bool C111_005DF310_005DF310::IsCellCovered(unsigned x, unsigned y, bool *out)
{
    bool r = false;
    if (out)
    {
        *out = r;
    }
    int n = (*(E111_005DF310_005DF310 * *)&end) - beg;
    for (int i = 0; i < n; i++)
    {
        E111_005DF310_005DF310 * c_15 = beg;
        E111_005DF310_005DF310 *e = &beg[i];
        if (e->a == x && e->b == y)
        {
            r = true;
            if (out && e->f == 0xff)
            {
                *out = true;
                break;
            }
        }
    }
    return r;
}
#pragma code_seg()
