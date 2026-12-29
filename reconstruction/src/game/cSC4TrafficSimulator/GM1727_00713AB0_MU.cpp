//@@block 00713AB0
struct G119_E_00713AB0_00713AB0 { unsigned short a, b; int c; };
struct G119_R_00713AB0_00713AB0 { unsigned char *row; int a, b; };
struct G119_T_00713AB0_00713AB0 {
    char pad_u1[0x4c]; G119_R_00713AB0_00713AB0 *rows;
    char pad_0x50[0x88 - 0x50]; G119_E_00713AB0_00713AB0 *e88;
    char pad_0x8c[0x94 - 0x8c]; G119_E_00713AB0_00713AB0 *e94;
    char pad_0x98[0xa0 - 0x98]; G119_E_00713AB0_00713AB0 *ea0;
    char pad_0xa4[0xac - 0xa4]; G119_E_00713AB0_00713AB0 *eac;
    char pad_0xb0[0x194 - 0xb0]; int max;
    char pad_0x198[0x1b0 - 0x198]; int cnt[4];
    char F_007138B0_00713AB0();
    void Remove(int bit, int x, int y);
};
#pragma code_seg(".text$00713AB0")
void G119_T_00713AB0_00713AB0::Remove(int bit, int x, int y)
{
    G119_E_00713AB0_00713AB0 *e;
    if (x < 0)
    {
        e = e88 + y;
    }
    else
    {
        if (x > max)
        {
            e = ea0 + y;
        }
        else
        {
            if (y < 0)
            {
                e = e94 + x;
            }
            else
            {
                e = eac + x;
            }
        }
    }
    if (e)
    {
        e->a &= ~(1 << bit);
        if (e->a == 0)
        {
            e->b = 0;
            F_007138B0_00713AB0();
            unsigned v = rows[x + 1].row[y + 1];
            for (int i = 0; i < 4; i++)
                if (v & (1 << i))
                    cnt[i]--;
            rows[x + 1].row[y + 1] = 0;
        }
    }
}
#pragma code_seg()






