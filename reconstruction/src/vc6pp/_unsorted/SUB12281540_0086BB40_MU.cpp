// flags: vc6pp
extern void *DAT_00b529d0_0086BB40;
extern void *DAT_00b52a78_0086BB40;
extern void *DAT_00b529a0_0086BB40[2];
extern void *DAT_00b529b0_0086BB40[];
extern unsigned char DAT_00b52885_0086BB40;
void G126F_00864d10_0086BB40();
void G126F_00864d30_0086BB40();
void G126F_00868b80_0086BB40(void *p);
void G126F_0086b770_0086BB40(int v);
#pragma code_seg(".text$0086BB40")
void G126Fn_0086BB40()
{
    G126F_00864d10_0086BB40();
    if (DAT_00b529d0_0086BB40)
    {
        G126F_00868b80_0086BB40(DAT_00b529d0_0086BB40);
        DAT_00b529d0_0086BB40 = 0;
    }
    if (DAT_00b52a78_0086BB40)
    {
        G126F_00868b80_0086BB40(DAT_00b52a78_0086BB40);
        DAT_00b52a78_0086BB40 = 0;
    }
    for (int i = 0; i < 2; ++i)
    {
        if (DAT_00b529a0_0086BB40[i])
        {
            G126F_00868b80_0086BB40(DAT_00b529a0_0086BB40[i]);
            DAT_00b529a0_0086BB40[i] = 0;
        }
    }
    int j = 0;
    if (DAT_00b52885_0086BB40 > 0)
    {
        do
        {
            if (DAT_00b529b0_0086BB40[j])
            {
                G126F_00868b80_0086BB40(DAT_00b529b0_0086BB40[j]);
                DAT_00b529b0_0086BB40[j] = 0;
            }
            j++;
        }
        while (j < DAT_00b52885_0086BB40);
    }
    G126F_0086b770_0086BB40(0x40000000);
    G126F_00864d30_0086BB40();
}
#pragma code_seg()


// submitted: devol-tool; model none (volatile removed by script)
