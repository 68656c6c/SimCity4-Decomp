typedef unsigned int uint;
typedef unsigned long long ulonglong_0061A850;
typedef signed char sbyte_0061A850;
typedef int code(...);
 typedef unsigned short wchar_t;
uint __fastcall FUN_007d2970_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d2990_0061A850(int,int,int,int,int,int);
uint __fastcall FUN_007d29f0_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d2d20_0061A850(int);
uint __fastcall FUN_007d31b0_0061A850(int,int,int);
uint __fastcall FUN_007d3290_0061A850(int);
uint __fastcall FUN_007d4070_0061A850(int,int,int,int);
uint __fastcall FUN_007d41e0_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d4280_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d4530_0061A850(int,int,int);
extern unsigned char DAT_00aa7d28_0061A850;
extern unsigned char DAT_00aa7d34_0061A850;
extern unsigned char DAT_00b0b374_0061A850;
extern unsigned char DAT_00b0b388_0061A850;
extern unsigned char DAT_00b43cf4_0061A850;
extern unsigned char DAT_00b45268_0061A850;
extern unsigned char DAT_00b45270_0061A850;


#define FUN_007d4530_0061A850(a) FUN_007d4530_0061A850((int)arg2,0,(int)(a))
#define FUN_007d2d20_0061A850() FUN_007d2d20_0061A850((int)arg2)
#define FUN_007d3290_0061A850() FUN_007d3290_0061A850((int)arg2)
#define FUN_007d31b0_0061A850(a) FUN_007d31b0_0061A850((int)arg2,0,(int)(a))
#define FUN_007d41e0_0061A850(a,b,c) FUN_007d41e0_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d4280_0061A850(a,b,c) FUN_007d4280_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d2970_0061A850(a,b,c) FUN_007d2970_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d29f0_0061A850(a,b,c) FUN_007d29f0_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d4070_0061A850(a,b) FUN_007d4070_0061A850((int)arg2,0,(int)(a),(int)(b))
#define FUN_007d2990_0061A850(a,b,c,d) FUN_007d2990_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c),(int)(d))
extern unsigned char DAT_00b0b374_0061A850; extern unsigned char DAT_00b43cf4_0061A850; extern unsigned char DAT_00b45260_0061A850;
extern unsigned char DAT_00b45268_0061A850; extern unsigned char DAT_00b45270_0061A850; extern unsigned char DAT_00b0b388_0061A850;
extern unsigned char DAT_00aa7d34_0061A850; extern unsigned char DAT_00aa7d28_0061A850;
struct g22a_DC_0061A850 {
    char unknown_0x00[0x14]; int f14; char unknown_0x18[0x2c]; int f44;
    void SetRenderState(void*);
    void ResetModelViewTransform();
    void SetSelfLitShade(void*);
    void ResetShade();
    int SetTexWrapModes(int, int, int);
    void SetTexFiltering(int, int, int);
    void SetVertexBuffer(int, int, void*);
    void SetTexture(int, int);
    void DrawPrimsIndexed(int, int, short*);
    void DrawPrims(int, int, int, float*);
};
struct g22a_Sub_0061A850 { int a; unsigned mask; };
struct g22a_Info_0061A850 { unsigned char count; char pad_u1[7]; unsigned mask; g22a_Sub_0061A850* arr; };
struct g22a_Elem_0061A850 { int id; float v[18]; };
struct g22a_Cam_0061A850 {
    virtual void aa0(); virtual void aa1(); virtual void aa2(); virtual void aa3();
    virtual void aa4(); virtual void ab0(); virtual void ab1(); virtual void ab2();
    virtual void ab3(); virtual void ab4(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void ca0(); virtual void ca1(); virtual void ca2(); virtual void ca3();
    virtual void ca4(); virtual void cb0(); virtual void cb1(); virtual void cb2();
    virtual void cb3(); virtual void cb4();
    virtual float Dist(float, float);
    virtual void da0(); virtual void da1(); virtual void da2(); virtual void da3();
    virtual void da4(); virtual void db0(); virtual void db1(); virtual void db2();
    virtual void db3(); virtual void db4(); virtual void ea0(); virtual void ea1();
    virtual void ea2(); virtual void ea3(); virtual void ea4(); virtual void eb0();
    virtual void eb1(); virtual void eb2(); virtual void eb3(); virtual void eb4();
    virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8();
    virtual void vfn_0xdc(); virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8();
    virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void ga0(); virtual void ga1();
    virtual void ga2(); virtual void ga3(); virtual void ga4(); virtual void gb0();
    virtual void gb1(); virtual void gb2(); virtual void gb3(); virtual void gb4();
    virtual void ha0(); virtual void ha1(); virtual void ha2(); virtual void ha3();
    virtual void ha4(); virtual void hb0(); virtual void hb1(); virtual void hb2();
    virtual void hb3(); virtual void hb4(); virtual void i0(); virtual void i1();
    virtual bool UseDist();
};
struct g22a_A_0061A850 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void b0(); virtual void b1(); virtual void b2();
    virtual bool HasFlag_0061A850(unsigned);
    virtual bool HasAnyFlag_0061A850(unsigned);
    virtual void ca0(); virtual void ca1(); virtual void ca2(); virtual void ca3();
    virtual void ca4(); virtual void cb0(); virtual void cb1(); virtual void cb2();
    virtual void cb3(); virtual void cb4(); virtual void da0(); virtual void da1();
    virtual void da2(); virtual void da3(); virtual void da4(); virtual void db0();
    virtual void db1(); virtual void db2(); virtual void db3(); virtual void db4();
    virtual void ea0(); virtual void ea1(); virtual void ea2(); virtual void ea3();
    virtual void ea4(); virtual void eb0(); virtual void eb1(); virtual void eb2();
    virtual void eb3(); virtual void eb4(); virtual void vfn_0xa0(); virtual void vfn_0xa4();
    virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0();
    virtual g22a_Info_0061A850* GetInfo_0061A850();
    virtual void ga0(); virtual void ga1(); virtual void ga2(); virtual void ga3();
    virtual void ga4(); virtual void gb0(); virtual void gb1(); virtual void gb2();
    virtual void gb3(); virtual void gb4(); virtual void ha0(); virtual void ha1();
    virtual void ha2(); virtual void ha3(); virtual void ha4(); virtual void hb0();
    virtual void hb1(); virtual void hb2(); virtual void hb3(); virtual void hb4();
    virtual void i0(); virtual void i1(); virtual void vfn_0x110();
    virtual bool HasExtra_0061A850();
    virtual void vfn_0x118(); virtual void vfn_0x11c(); virtual void vfn_0x120(); virtual void vfn_0x124();
    virtual void vfn_0x128(); virtual void vfn_0x12c();
    virtual void DrawExtra_0061A850(g22a_DC_0061A850*, bool, void*, bool);
    virtual int** GetTex_0061A850(int, int);
    virtual void Prepare_0061A850(g22a_DC_0061A850*);
    virtual void SetLight_0061A850(int);
};
struct g22a_B_0061A850 {
    virtual void aa0(); virtual void aa1(); virtual void aa2(); virtual void aa3();
    virtual void aa4(); virtual void ab0(); virtual void ab1(); virtual void ab2();
    virtual void ab3(); virtual void ab4(); virtual void b0(); virtual void b1();
    virtual void b2(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual int GetHighlight_0061A850();
    char pad_u2[0x94];
    char vb[0xf];
    unsigned char fab;
    char pad_u3[0x50];
    int fc;
    int f100;
    char p2;
    unsigned char f105;
    char pad_u4[0x12];
    g22a_Elem_0061A850* begin;
    g22a_Elem_0061A850* end;
    char pad_u5[0x5c];
};
struct g22a_C_0061A850 { virtual int Draw(g22a_DC_0061A850*, bool); };
struct g22a_Occ_0061A850 : g22a_A_0061A850, g22a_B_0061A850, g22a_C_0061A850 { int Draw(g22a_DC_0061A850*, bool); };
#undef FUN_007d4530
#pragma code_seg(".text$0061A850")
int g22a_Occ_0061A850::Draw(g22a_DC_0061A850* dc, bool hl)
{
    void* rs;
    int** tex[2];
    if (*(int*)&DAT_00b0b374_0061A850 != dc->f14)
        Prepare_0061A850(dc);
    if (!HasFlag_0061A850(0x8000))
        SetLight_0061A850(dc->f44);
    rs = &DAT_00b45260_0061A850;
    if (HasFlag_0061A850(0x80000) || (HasFlag_0061A850(0x40000000) && fab == 0xff)) {
        g22a_Info_0061A850* info = GetInfo_0061A850();
        unsigned m = info->mask;
        for (unsigned char k = 0; k < info->count; k++)
            m |= info->arr[k].mask;
        if (m != 0x3010000 && m != 0x30100 && m != 0x301 && m != 0x1000003 && m != 0x1000000 &&
            m != 0x10000 && m != 0x100 && m != 1 && m != 0x3000000 && m != 0x30000 && m != 0x300 && m != 3)
            rs = &DAT_00b45268_0061A850;
    }
    dc->SetRenderState(rs);
    dc->ResetModelViewTransform();
    if (hl) {
        if (!GetHighlight_0061A850())
            return 1;
        dc->SetSelfLitShade(&DAT_00b0b388_0061A850);
    } else {
        dc->ResetShade();
    }
    if (HasAnyFlag_0061A850(0x6000000)) {
        tex[0] = f100 ? GetTex_0061A850(f100, 0) : 0;
        tex[1] = GetTex_0061A850(fc + f105 * 16, fc);
        if (tex[1]) {
            dc->SetTexWrapModes(2, 2, 0);
            dc->SetTexFiltering(1, 1, 0);
            dc->SetVertexBuffer(10, 4, vb);
            for (int i = 0; i < 2; i++) {
                if (tex[i]) {
                    dc->SetTexture(**tex[i], 0);
                    short* idx = HasFlag_0061A850(0x1000000) ? (short*)&DAT_00aa7d34_0061A850 : (short*)&DAT_00aa7d28_0061A850;
                    if (HasFlag_0061A850(0x2000000))
                        dc->DrawPrimsIndexed(0, 3, idx);
                    if (HasFlag_0061A850(0x4000000))
                        dc->DrawPrimsIndexed(0, 3, idx + 3);
                    if (hl) {
                        dc->SetRenderState(&DAT_00b45270_0061A850);
                        dc->SetTexWrapModes(2, 2, 0);
                        dc->SetTexFiltering(1, 1, 0);
                        if (HasFlag_0061A850(0x2000000))
                            dc->DrawPrimsIndexed(0, 3, idx);
                        if (HasFlag_0061A850(0x4000000))
                            dc->DrawPrimsIndexed(0, 3, idx + 3);
                        dc->SetRenderState(rs);
                    }
                }
            }
            bool b = HasExtra_0061A850();
            if (b)
                DrawExtra_0061A850(dc, hl, rs, b);
        }
    }
    if (begin != end) {
        dc->SetTexWrapModes(3, 3, 0);
        dc->SetTexFiltering(1, 1, 0);
        g22a_Cam_0061A850* cam = *(g22a_Cam_0061A850**)&DAT_00b43cf4_0061A850;
        bool useDist = cam->UseDist();
        g22a_Elem_0061A850* last = end;
        for (g22a_Elem_0061A850* e = begin; e != last; e++) {
            if (useDist && (*(g22a_Cam_0061A850**)&DAT_00b43cf4_0061A850)->Dist(e->v[0], e->v[2]) > e->v[1])
                continue;
            int** t = GetTex_0061A850(e->id, 0);
            if (!t)
                continue;
            dc->SetTexture(**t, 0);
            dc->DrawPrims(0, 10, 3, e->v);
            if (hl) {
                dc->SetRenderState(&DAT_00b45270_0061A850);
                dc->SetTexWrapModes(3, 3, 0);
                dc->SetTexFiltering(1, 1, 0);
                dc->DrawPrims(0, 10, 3, e->v);
                dc->SetRenderState(rs);
            }
        }
    }
    if (hl)
        dc->ResetShade();
    return 1;
}
#pragma code_seg()
















