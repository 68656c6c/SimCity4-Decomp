void RZSTLFree(void *block);
struct gm1255_I_7A8A60 { virtual void a(); virtual void b(); virtual void Release(); };
struct gm1255_RP_7A8A60 { gm1255_I_7A8A60 *p; ~gm1255_RP_7A8A60() { if (p) p->Release(); } };
struct gm1255_S_7A8A60 { void *p; ~gm1255_S_7A8A60() { if (p) RZSTLFree(p); } };
struct gm1255_Arr_7A8A60 { void *p; ~gm1255_Arr_7A8A60() { operator delete(p); p = 0; } };
struct gm1255_A_7A8A60 { ~gm1255_A_7A8A60(); virtual void a0(); char unknown_0x04[0xd4]; };
struct gm1255_B_7A8A60 { virtual void b0(); };
struct gm1255_C_7A8A60 { virtual void c0(); };
struct gm1255_D_7A8A60 : gm1255_A_7A8A60, gm1255_B_7A8A60, gm1255_C_7A8A60 {
    char unknown_0xe0[0x10];
    gm1255_RP_7A8A60 f0, f4;
    char unknown_0xf8[0x10];
    gm1255_S_7A8A60 s108;
    char unknown_0x10c[8];
    gm1255_Arr_7A8A60 a114;
    char pad_0x118[0x960 - 0x118];
    gm1255_S_7A8A60 s960;
    ~gm1255_D_7A8A60();
    void a0();
    void b0();
    void c0();
};
#pragma code_seg(".text$007A8A60")
gm1255_D_7A8A60::~gm1255_D_7A8A60()
{
}
#pragma code_seg()



