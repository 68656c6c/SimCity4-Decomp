//@@block 0073D180

struct Rect_D180_0073D180 { int x1, y1, x2, y2; };
struct TCell_D180_0073D180 { float h; int pad[8]; };
struct Terr_D180_0073D180 { char pad_u1[0x38]; int width; char pad_0x3c[0x6c - 0x3c]; TCell_D180_0073D180 *cells; char pad_0x70[0x7c - 0x70]; float seaLevel; };
struct WCell_D180_0073D180 { float depth; float a, b, c; int p[3]; float g; int q; };
struct Water_D180_0073D180
{
    char pad_u2[0x14];
    Terr_D180_0073D180 *terrain;
    WCell_D180_0073D180 *cells;
    void ResetWaterToSeaLevel(const Rect_D180_0073D180 &r);
};
#pragma code_seg(".text$0073D180")
void Water_D180_0073D180::ResetWaterToSeaLevel(const Rect_D180_0073D180 &r)
{
    for (int y = r.y1; y <= r.y2; y++)
    {
        int idx = terrain->width * y + r.x1;
        for (int x = r.x1; x <= r.x2; x++, idx++)
        {
            WCell_D180_0073D180 &c = cells[idx];
            c.depth = terrain->seaLevel - terrain->cells[idx].h;
            c.a = 0.0f;
            c.b = 0.0f;
            c.c = 0.0f;
            c.g = 0.0f;
        }
    }
}
#pragma code_seg()







