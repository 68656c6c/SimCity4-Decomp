// flags: vc6pp
struct G132L_D_0086E630 {
 char pad[0x2c];
 void (__cdecl *f2c)(unsigned, int);
 void (__cdecl *f30)(unsigned, unsigned, int);
 int v34;
};
struct G132L_E_0086E630 { unsigned short flag; unsigned short idx; unsigned data; };
extern int DAT_00b52a98_0086E630;
extern G132L_E_0086E630 DAT_00b52a9c_0086E630[];
extern G132L_D_0086E630 *DAT_00b52d9c_0086E630[];
#pragma code_seg(".text$0086E630")
void __cdecl SNDPKTPLAYI_flushcallbackdata()
{
    int i;
    for (i = 0; i < DAT_00b52a98_0086E630; i++)
    {
        G132L_E_0086E630 *e = &DAT_00b52a9c_0086E630[i];
        G132L_D_0086E630 *d = DAT_00b52d9c_0086E630[e->idx];
        if (e->flag == 0)
            d->f30(e->idx, e->data, d->v34);
        else
            d->f2c(e->data, d->v34);
    }
    DAT_00b52a98_0086E630 = 0;
}
#pragma code_seg()
