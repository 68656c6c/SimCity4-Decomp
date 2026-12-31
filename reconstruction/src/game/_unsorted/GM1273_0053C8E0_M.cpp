

struct gm1273_U_53C8E0 { virtual void u0(); virtual void u1(); virtual void Release(); };
struct gm1273_RP_53C8E0 { gm1273_U_53C8E0 *p; ~gm1273_RP_53C8E0() { if (p) p->Release(); } };
struct gm1273_M_53C8E0 { char m[0x14]; ~gm1273_M_53C8E0(); };
struct gm1273_B_53C8E0 { char b[0x200]; ~gm1273_B_53C8E0(); };
struct gm1273_C_53C8E0 : gm1273_B_53C8E0 {
    gm1273_RP_53C8E0 r200, r204;
    char pad_0x208[0x224 - 0x208];
    gm1273_RP_53C8E0 r224, r228;
    gm1273_M_53C8E0 m22c;
    gm1273_M_53C8E0 m240;
    ~gm1273_C_53C8E0();
};
#pragma code_seg(".text$0053C8E0")
gm1273_C_53C8E0::~gm1273_C_53C8E0()
{
}
#pragma code_seg()




