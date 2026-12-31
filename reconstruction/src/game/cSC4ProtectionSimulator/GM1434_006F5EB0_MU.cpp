struct G705_006F5EB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int W(); virtual int H(); };
struct P705_006F5EB0 { char pad_u1[0x78]; G705_006F5EB0* grid; char pad_0x7c[0x98 - 0x7c]; float scale; void Calc(int, int, int, char**, char**); };
#define CELL705(i) \
    { \
        int t = *(short*)(*(char**)(*src + off) + (y + i) * 2); \
        float f = (float)t * scale + 12582912.0f; \
        int v = *(int*)&f - 0x4b400000; \
        if (v > 255) v = 255; \
        else if (v < 0) v = 0; \
        *(char*)(*(char**)(*dst + off) + y + i) = (char)v; \
    }
#pragma code_seg(".text$006F5EB0")
void P705_006F5EB0::Calc(int x, int y0, int r, char** src, char** dst)
{
    int xmin = x - r;
    int ymin = y0 - r;
    int ymax = y0 + r;
    int xmax = x + r;
    if (xmin < 0)
    {
        xmin = 0;
    }
    if (ymin < 0)
    {
        ymin = 0;
    }
    if (xmax > grid->W() - 1)
    {
        xmax = grid->W() - 1;
    }
    if (ymax > grid->H() - 1)
    {
        ymax = grid->H() - 1;
    }
    for (int i = xmin; i <= xmax; i++)
    {
        for (int y = ymin; y <= ymax; y++)
        {
            int t = ((short**)*src)[i * 3][y];
            float f = (float)t * scale + 12582912.0f;
            int v = *(int*)&f - 0x4b400000;
            if (v > 255) v = 255;
            else if (v < 0) v = 0;
            ((char**)*dst)[i * 3][y] = (char)v;
        }
    }
}
#pragma code_seg()
















