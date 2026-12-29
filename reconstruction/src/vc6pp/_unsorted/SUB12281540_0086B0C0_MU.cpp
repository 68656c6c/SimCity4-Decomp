// flags: vc6pp
void __cdecl SNDSYS_entercritical_0086B0C0(void);          // 0x864D10
void __cdecl SNDSYS_leavecritical_0086B0C0(void);          // 0x864D30
int __cdecl SNDSYS_alloc_0086B0C0(int size);               // 0x868A60
void __cdecl SNDSYS_memclear_0086B0C0(int p, int size);    // 0x8688B0
int __cdecl SNDSYS_start_0086B0C0(void);                   // 0x86A930
extern int DAT_00b50900_0086B0C0;
extern unsigned int DAT_00b50904_0086B0C0;
extern int DAT_00b50908_0086B0C0;
extern unsigned char DAT_00b5095d_0086B0C0;
extern unsigned short DAT_00b50960_0086B0C0[];
extern short DAT_00b50a80_0086B0C0;
extern unsigned char DAT_00b508e8_0086B0C0;
extern int DAT_00b508ec_0086B0C0[2];
extern int DAT_00b508f4_0086B0C0[2];
#pragma code_seg(".text$0086B0C0")
int __cdecl SNDSYS_init_0086B0C0(void)
{
    int i, n;
    int* p;
    *(unsigned short*)&DAT_00b50904_0086B0C0 = 0x100;
    SNDSYS_entercritical_0086B0C0();
    for (i = 0; i < DAT_00b5095d_0086B0C0; i++) {
        if (((unsigned char)DAT_00b50960_0086B0C0[i] & 0x11) == 0x11) {
            DAT_00b50908_0086B0C0 = SNDSYS_alloc_0086B0C0((DAT_00b50904_0086B0C0 & 0xffff) << 3);
            break;
        }
        DAT_00b50908_0086B0C0 = 0;
    }
    DAT_00b50900_0086B0C0 = SNDSYS_alloc_0086B0C0(DAT_00b50a80_0086B0C0 * 0x104);
    SNDSYS_memclear_0086B0C0(DAT_00b50900_0086B0C0, DAT_00b50a80_0086B0C0 * 0x104);
    if (DAT_00b508e8_0086B0C0) {
        p = DAT_00b508f4_0086B0C0;
        do {
            int m = SNDSYS_alloc_0086B0C0(0x2020);
            p[-2] = m;
            m += 8;
            *p = m;
            if (m & 0xf) {
                do
                    m += 4;
                while (m & 0xf);
                *p = m;
            }
            p++;
        } while ((int)p < (int)(DAT_00b508f4_0086B0C0 + 2));
    }
    SNDSYS_leavecritical_0086B0C0();
    return SNDSYS_start_0086B0C0();
}
#pragma code_seg()
// submitted: noratheexplora; model claude
