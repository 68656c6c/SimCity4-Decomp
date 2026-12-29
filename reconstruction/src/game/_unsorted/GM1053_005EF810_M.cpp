//@@block 005EF810
#undef M
#define M(T,o) (*(T*)((char*)s + (o)))
struct B5E { void Ctor(); };
struct Mi5E { void Ctor(int); };
extern char DAT_00aa4b90[]; extern char DAT_00aa1f38[];
extern char DAT_00aa4b30[]; extern char DAT_00aa4b20[]; extern char DAT_00aa4a98[];
extern char DAT_00aa4a7c[]; extern char DAT_00aa4a18[]; extern char DAT_00aa4a00[];
extern char DAT_00aa49fc[]; extern char DAT_00aa49b0[];
extern int DAT_00b231a0;
#pragma code_seg(".text$005EF810")
char *__fastcall FUN_005ef810(char *s, int, int most)
{
    if (most != 0) {
        M(void *, 0x6c) = DAT_00aa4b90;
        M(void *, 0xd4) = DAT_00aa1f38;
    }
    ((B5E *)s)->Ctor();
    ((Mi5E *)(s + 0x68))->Ctor(0);
    M(void *, 0) = DAT_00aa4b30;
    M(void *, 4) = DAT_00aa4b20;
    M(void *, 8) = DAT_00aa4a98;
    M(void *, 0xc) = DAT_00aa4a7c;
    M(void *, 0x10) = DAT_00aa4a18;
    M(void *, 0x24) = DAT_00aa4a00;
    M(void *, 0x68) = DAT_00aa49fc;
    M(void *, M(int *, 0x6c)[1] + 0x6c) = DAT_00aa49b0;
    M(int, M(int *, 0x6c)[1] + 0x68) = M(int *, 0x6c)[1] - 0x68;
    M(int, 0x94) = 0;
    M(int, 0x98) = 0;
    M(int, 0x9c) = 0;
    M(volatile int, 0xa0) = DAT_00b231a0;
    M(volatile int, 0xa4) = DAT_00b231a0;
    M(volatile int, 0xa8) = DAT_00b231a0;
    M(volatile int, 0xac) = DAT_00b231a0;
    M(volatile int, 0xb0) = DAT_00b231a0;
    M(volatile int, 0xb4) = DAT_00b231a0;
    M(int, 0xa0) = 0x3f800000;
    M(int, 0xa4) = 0x3f800000;
    M(int, 0xa8) = 0x3f800000;
    M(int, 0xac) = 0;
    M(int, 0xb0) = 0;
    M(int, 0xb4) = 0;
    M(int, 0xb8) = 0;
    M(int, 0xbc) = 0;
    M(int, 0xc0) = 0;
    M(int, 0xc4) = DAT_00b231a0;
    M(int, 0xc8) = DAT_00b231a0;
    M(int, 0xcc) = DAT_00b231a0;
    return s;
}
#pragma code_seg()











