#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Sub504_00504980 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char q(int); };
struct Gx504_00504980 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual char c(); };
extern Gx504_00504980 *DAT_00b43d3c_00504980;
extern const float DAT_00b21d20_00504980;
extern const float DAT_00b09964_00504980;
struct Air504_00504980 {
    V16 V16 V16 V4 V4 V1 V1 V1 virtual int s59_00504980();
    V16 V1 virtual void s77_00504980(bool);
    virtual void s78_00504980(float);
    V4 virtual void s83_00504980(float);
    V16 virtual void s100_00504980(int, int);
    V1 V1 virtual void s103_00504980(float);
    virtual void s104_00504980();
    V1 V1 virtual void s107_00504980();
    V1 virtual void s109_00504980(float);
    V16 V1 V1 virtual void s128_00504980();
    Sub504_00504980 sub;
    char pad_0x8[0x1e8 - 8]; char f1e8; char pad_u1[3]; int i1ec; char pad_0x1f0[0x1fc - 0x1f0]; float f1fc;
    char pad_0x200[0x228 - 0x200]; char f228; char pad_u2[3]; float f22c;
    void PG_00504980(float);
    void UP_00504980(float);
    char DoAnimationTick(int a, float dt);
};
#pragma code_seg(".text$00504980")
char Air504_00504980::DoAnimationTick(int a, float dt) {
    float d = dt * 0.001f;
    if (!f1e8) {
        d = (DAT_00b43d3c_00504980->c() ? DAT_00b21d20_00504980 : DAT_00b09964_00504980) * d;
    }
    if (d > 0.2f) d = 0.2f;
    if (f22c > 0.0f) f22c = f22c - d;
    s83_00504980(dt);
    s103_00504980(dt);
    s109_00504980(dt);
    s77_00504980(f1fc > 0.0f && i1ec != 1);
    s78_00504980(dt);
    if (s59_00504980() != 0x10) {
        PG_00504980(d);
        UP_00504980(d);
        s107_00504980();
        s104_00504980();
        s100_00504980(1, 1);
    }
    if (f228 && f22c <= 0.0f && sub.q(0x4303)) f228 = 0;
    s128_00504980();
    return 1;
}
#pragma code_seg()






