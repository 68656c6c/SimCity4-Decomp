//@@block 00744E60
struct E_744_00744E60 { float f0; char pad_0xad[0x1f]; unsigned char flags; };
struct T_744_00744E60 { float f0; char pad_0xad[0x20]; };
struct Sub_744_00744E60 { char pad_0xad[0x18]; T_744_00744E60* arr; };
extern float DAT_00b0d5dc_00744E60;
extern float DAT_00b0d5e0_00744E60;
struct C_744_00744E60 {
    char pad_0xad[0x24]; Sub_744_00744E60* s24; char pad_0x28[0x6c - 0x28]; E_744_00744E60* e6c; char pad_0x70[0x7c - 0x70]; float m7c;
    void F(int idx, float val);
};
#pragma code_seg(".text$00744E60")
void C_744_00744E60::F(int idx, float val)
{
    E_744_00744E60* e = &e6c[idx];
    if (!(e->flags & 0x40))
    {
        float* t = &s24->arr[idx].f0;
        float s = *t + e->f0;
        e->f0 = val; // KEEP-WORSE
        if (e->f0 < val)
        {
            if (val <= DAT_00b0d5dc_00744E60)
            {
                *(int*)&e->f0 = *(int*)&val;
            }
            else
            {
                *(int*)&e->f0 = *(int*)&DAT_00b0d5dc_00744E60;
            }
        }
        else
        {
            if (e->f0 > val)
            {
                *(int*)&e->f0 = val >= DAT_00b0d5e0_00744E60 ? *(int*)&val : *(int*)&DAT_00b0d5e0_00744E60;
            }
        }
        if (!(*t > 0.0f))
        {
            if (!(e->f0 < m7c))
            {
                return;
            }
            s = m7c;
        }
        *t = s - e->f0;
    }
}
#pragma code_seg()















