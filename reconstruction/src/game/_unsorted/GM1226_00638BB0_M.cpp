//@@block 00638BB0
typedef unsigned int uint;

struct HT_00638BB0 { int Ins(int *k); };
struct C_00638BB0 { void F(HT_00638BB0 *out); };
#pragma code_seg(".text$00638BB0")
void C_00638BB0::F(HT_00638BB0 *out)
{
    int arg1 = (int)this;
    int i1;
    int i2;
    int i3;
    int i4;
    uint u5;
    int i6;
    int loc_8;
    i2 = *(int *)(arg1 + 0xe4);
    i3 = *(int *)(arg1 + 0xe8);
    if (i2 != i3)
    {
        do
        {
            if (*(int *)(i2 + 0xc) >= *(int *)(arg1 + 0x78))
            {
                return;
            }
            i4 = *(int *)(i2 + 8);
            if (i4 <= *(int *)(i2 + 0xc))
            {
                i1 = *(int *)(arg1 + 0x54);
                i6 = i4 * 0xc;
                do
                {
                    u5 = *(uint *)(i6 + i1);
                    if (u5 <= *(uint *)(i6 + 4 + i1))
                    {
                        do
                        {
                            loc_8 = *(int *)(*(int *)(arg1 + 0x60) + 4 + u5 * 8) * 0x10000 +
                        *(int *)(*(int *)(arg1 + 0x60) + u5 * 8);
                            out->Ins(&loc_8);
                            i1 = *(int *)(arg1 + 0x54);
                            u5 = u5 + 1;
                        }
                        while (u5 <= *(uint *)(i6 + 4 + i1));
                    }
                    i4 = i4 + 1;
                    i6 = i6 + 0xc;
                }
                while (i4 <= *(int *)(i2 + 0xc));
            }
            i2 = i2 + 0x10;
        }
        while (i2 != i3);
    }
    return;
}
#pragma code_seg()




