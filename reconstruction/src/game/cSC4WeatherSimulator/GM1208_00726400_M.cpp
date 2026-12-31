#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Row { unsigned char *b, *e, *cap; };
struct cIRng { int Range_009136df(int lo, int hi); };
struct cIClimate {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void GetRange(unsigned char *lo, unsigned char *hi); };
struct cIXw { V16 V16 V1 V1 V1 virtual cIClimate *Get(); };
extern cIXw *DAT_00b43c94;
struct cSC4WeatherSimulator {
    char unknown_0x00[0x2c]; int h; int w; char pad_0x34[0xe8 - 0x34]; Row *rows; char pad_0xec[0x148 - 0xec]; cIRng rng;
    void GenerateMoistureVariation();
};
#pragma code_seg(".text$00726400")
void cSC4WeatherSimulator::GenerateMoistureVariation()
{
    unsigned char lo = 60, hi = 100;
    cIClimate *c = DAT_00b43c94->Get();
    if (c) c->GetRange(&lo, &hi);
    unsigned char cur = (lo + hi) / 2;
    for (int y = 0; y < h; y++) {
        Row *row = &rows[y];
        for (int x = 0; x < w; x++) {
            if (y > 0) cur = (rows[y - 1].b[x] + cur) / 2;
            int r = rng.Range_009136df(-10, 10);
            if (cur + r < lo) cur = lo;
            else if (cur + r > hi) cur = hi;
            else cur += r;
            row->b[x] = cur;
        }
    }
}
#pragma code_seg()




