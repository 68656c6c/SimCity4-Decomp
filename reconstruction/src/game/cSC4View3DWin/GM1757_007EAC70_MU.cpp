#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Tex_007EAC70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual char Has(int f); virtual void Clr(int f);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void Set(int a, int b); };
struct Font_007EAC70 { V16 V16 V4 V4 V4 V1 V1 virtual void Measure(const char* s, int n, int* r, int a, int b); V4 V1 virtual void Draw(Tex_007EAC70* t, int* r, const char* s, int n, int m, int c, int f, int a, int b); V1 V1 virtual char Begin(Tex_007EAC70* t); virtual void End(Tex_007EAC70* t); };
struct WCM_007EAC70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Font_007EAC70* Get(unsigned id); };
struct GS_007EAC70 { V16 V16 V1 V1 virtual int Color(int r, int g, int b); };
WCM_007EAC70* FUN_00913c72_007EAC70();
GS_007EAC70* FUN_00913c1a_007EAC70();
void RZSTLFree(void *block);
struct Str_007EAC70 {
    int vt; char* b; int c[3];
    void FUN_00578390();
    int FUN_0090e4b6();
    const char* FUN_009d7e63();
    __forceinline ~Str_007EAC70() { vt = 0xa80810; if (b != 0) RZSTLFree(b); }
};
void FUN_005f9ab0_007EAC70(int v, int n, Str_007EAC70* s);
struct E { int x, y, idx; };
extern E DAT_00b0e298_007EAC70[9];
struct View_007EAC70 { char p[0x3b0]; int m3b0; int m3b4; int m3b8; char q[0x3d0 - 0x3bc]; Tex_007EAC70* m3d0; int m3d4; void RenderCostIndicator(); };
#pragma code_seg(".text$007EAC70")
void View_007EAC70::RenderCostIndicator()
{
    int r[4];
    if ((m3b4 != 0) && (m3d0 != 0 && m3d4 != 0))
    {
        Font_007EAC70* font = FUN_00913c72_007EAC70()->Get(0xe2b14587);
        {
            int* c_44 = r;
            c_44[0] = 0;
            c_44[1] = 0;
            c_44[2] = 0;
            c_44[3] = 0;
            Str_007EAC70 s;
            s.FUN_00578390();
            FUN_005f9ab0_007EAC70(m3b0, 0, &s);
            int len = s.FUN_0090e4b6();
            if (font == 0)
            {
                font = FUN_00913c72_007EAC70()->Get(0x68963c4c);
                if (0 == font)
                {
                    return;
                }
            }
            font->Measure(s.FUN_009d7e63(), len, c_44, 0, 1);
            {
                int w = c_44[0] - c_44[2] + 0x7c;
                if (m3d0->Has(0x8001))
                {
                    m3d0->Set(0, 0);
                    m3d0->Clr(0x8001);
                }
                Tex_007EAC70* c_98 = m3d0;
                if (font->Begin(c_98))
                {
                    int colors[2];
                    switch (m3b8)
                    {
                        case 2:
                        colors[0] = FUN_00913c1a_007EAC70()->Color(0xff, 0xff, 0xff);
                        break;
                        case 1:
                        colors[0] = FUN_00913c1a_007EAC70()->Color(0xff, 0x28, 0x28);
                        break;
                        case 0:
                        colors[0] = FUN_00913c1a_007EAC70()->Color(0xff, 0xff, 0x28);
                        break;
                    }
                    colors[1] = FUN_00913c1a_007EAC70()->Color(0, 0, 0);
                    for (int i = 0; i < 9; i++)
                    {
                        {
                            int dx = DAT_00b0e298_007EAC70[i].x - c_44[0] + w;
                            int dy = DAT_00b0e298_007EAC70[i].y - c_44[1];
                            c_44[0] += dx;
                            c_44[1] += dy;
                            c_44[2] += dx;
                            c_44[3] += dy;
                            Tex_007EAC70* t = m3d0;
                            font->Draw(t, c_44, s.FUN_009d7e63(), len, 2, colors[DAT_00b0e298_007EAC70[i].idx], 0x8000000, 0, 0);
                        }
                    }
                    font->End(m3d0);
                }

            }
        }

    }
}
#pragma code_seg()






