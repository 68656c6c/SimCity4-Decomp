// flags: vc6pp
struct G88E_008656C0 { short n; char pad[30]; };
struct G88T_008656C0 { char pad[0x18]; G88E_008656C0 *tab; };
extern char DAT_00b50a78_008656C0;
extern G88T_008656C0 *DAT_00b508a0_008656C0;
void __cdecl G88A_00865880_008656C0(int a, int b, int c, int d);
void __cdecl G88B_00865A00_008656C0(int a, int b, int c);
void __cdecl G88C_00865C20_008656C0(int a);
#pragma code_seg(".text$008656C0")
int __cdecl SNDAEMSI_endevent(int a1, int *a2)
{
    int id = a2[0];
    int *p = a2 + 1;
    if (!DAT_00b50a78_008656C0)
    {
        return -10;
    }
    for (int i = 0; i < DAT_00b508a0_008656C0->tab[id].n; i++)
    {
        G88A_00865880_008656C0(*p, id, i, a1);
        p++;
    }
    G88B_00865A00_008656C0(id, 2, a1);
    G88C_00865C20_008656C0(1);
    return 0;
}
#pragma code_seg()
