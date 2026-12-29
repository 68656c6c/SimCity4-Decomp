//@@block 005E27C0
#include <vector>
struct Tex5E_005E27C0;
struct V5E_005E27C0 { float x, y, z; unsigned int c; float u, v; };
extern char DAT_00b230b4_005E27C0[];
struct DC5E_005E27C0 {
    char pad_0xad[0x14];
    int zoom;
    int rot;
    char pad_0x1c[0x44 - 0x1c];
    int f44;
    void FUN_007d2d20();
    void FUN_007d4530(void *state);
    void FUN_007d4070(Tex5E_005E27C0 *t, int stage);
    void FUN_007d2990(int a, int type, int count, V5E_005E27C0 *v);
};
struct A5E_005E27C0 {
    virtual void a0_005E27C0();
    char pad_0x4[0x64 - 4];
    unsigned char zoom;
    unsigned char rot;
    bool visible;
    char pad_0x67[0x78 - 0x67];
    signed char face;
    char pad_0x79[0x98 - 0x79];
    Tex5E_005E27C0 ***tex;
    std::vector<V5E_005E27C0> verts;
    int pada8;
};
struct Sub5E_005E27C0 { virtual int Draw(DC5E_005E27C0 *dc, bool skip); };
struct Wall5E_005E27C0 : A5E_005E27C0, Sub5E_005E27C0 {
    void FUN_005e1710_005E27C0(int oldZoom, int newZoom, DC5E_005E27C0 *dc);
    bool FUN_005e1bc0_005E27C0(bool a, int b, bool *ok, int c, int d, int e);
    int Draw(DC5E_005E27C0 *dc, bool skip);
    void SetRot_005E27C0(int r, bool *ok, DC5E_005E27C0 *dc)
    {
        rot = (unsigned char)r;
        FUN_005e1bc0_005E27C0(0, 1, ok, 0, 0, dc->f44);
    }
};
#pragma code_seg(".text$005E27C0")
int Wall5E_005E27C0::Draw(DC5E_005E27C0 *dc, bool skip)
{
    int res = 1;
    if (!skip)
    {
        if (dc->zoom != zoom)
        {
            FUN_005e1710_005E27C0(zoom, dc->zoom, dc);
        }
        int nr = dc->rot;
        if (nr != rot)
        {
            {
                SetRot_005E27C0(nr, &skip, dc);
            }
        }
        if (visible)
        {
            int fc = face; int r = dc->rot;
            if (fc == (r + 3) % 4 || fc == (r + 4) % 4)
            {
                if (tex)
                {
                    Tex5E_005E27C0 *t = **tex;
                    dc->FUN_007d2d20();
                    dc->FUN_007d4530(DAT_00b230b4_005E27C0);
                    dc->FUN_007d4070(t, 0);
                    dc->FUN_007d2990(0, 10, verts.size(), verts.begin());
                }
            }
        }
        return res;
    }
    return res;
}
#pragma code_seg()


