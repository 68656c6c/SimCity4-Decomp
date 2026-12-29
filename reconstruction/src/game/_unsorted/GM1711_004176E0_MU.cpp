// d26 draft batch: game-date helpers 0x417600-0x417AD0
typedef unsigned int uint32_t;
struct d26Tm_004176E0 { int a; int b; int c; int d; d26Tm_004176E0 *Ctor_9130BE(int a, unsigned char b, uint32_t year); d26Tm_004176E0 *Fn_912C42(void *buf, int n); };
extern int g_d26_B6289C, g_d26_B18BA8, g_d26_B18BAC_004176E0;
uint32_t *__cdecl d26Date_4176E0_004176E0(uint32_t *out, uint32_t year);   // 0x4176E0

#pragma code_seg(".text$004176E0")
uint32_t *d26Date_4176E0_004176E0(uint32_t *out, uint32_t year)
{
    d26Tm_004176E0 t;
    t.Ctor_9130BE(10, 0x1f, year);
    *out = (t.Fn_912C42(&t.c, 7)->b - g_d26_B6289C) * 0x15180 + 0xe10 + g_d26_B18BA8;
    return out;
}
#pragma code_seg()
