struct Ter5D_005D5A90 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int W();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual float H1(int);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual float H2(int); };
extern Ter5D_005D5A90 *g_ter5d_005D5A90;
__forceinline int Rnd5D_005D5A90(float f) { float t = f * 0.0625f + 12582912.0f; return *(int *)&t - 0x4b400000; }
__forceinline const float &Max5D_005D5A90(const float &a, const float &b) { return a < b ? b : a; }
struct Fm5D_005D5A90 { char pad_u1[0x30]; float x0, y0, z0, x1, y1, z1; void SetupVertices_005D5A90(int, int, int); char AdjustHeightToTerrain(char force); };
#pragma code_seg(".text$005D5A90")
char Fm5D_005D5A90::AdjustHeightToTerrain(char force)
{
    int ix0 = Rnd5D_005D5A90(x0);
    int iz0 = Rnd5D_005D5A90(z0);
    int ix1 = Rnd5D_005D5A90(x1);
    int iz1 = Rnd5D_005D5A90(z1);
    int old = (int)((y1 - y0 + 16.0f) * 0.0625f);
    Ter5D_005D5A90 *t = g_ter5d_005D5A90;
    int w = t->W() + 1;
    float depth = 0.0f;
    for (int x = ix0; x <= ix1; x++) {
        for (int z = iz0; z <= iz1; z++) {
            int idx = w * z + x;
            if (x == ix0 || z == iz0 || x == ix1 || z == iz1) {
                float a = t->H1(idx);
                float b = t->H2(idx);
                float d = y1 - Max5D_005D5A90(a, b);
                if (depth < d)
                    depth = d;
            }
        }
    }
    int lvl = (int)((depth + 16.0f) * 0.0625f);
    if (lvl > old)
        y0 = y1 - (float)(lvl << 4);
    else if (!force)
        return 0;
    SetupVertices_005D5A90(1, 0, 0);
    return 1;
}
#pragma code_seg()
