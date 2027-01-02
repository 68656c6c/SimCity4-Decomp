#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Hist_006EC570 { int f[10]; };
struct Bud_006EC570 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual float Get(unsigned, int); };
extern Bud_006EC570 *DAT_00b43d90_006EC570;
extern float DAT_00b4a5b0_006EC570;
class Pow_006EC570 {
public:
    V16 V16 V16 virtual int GetX_006EC570();
    char unknown_0x04[0x34];
    int month;
    int cap;
    int used;
    char unknown_0x44[0x20];
    float ratio;
    char unknown_0x68[0x28];
    Hist_006EC570 h[12];
    int tot[10];
    char unknown_0x298[0x14];
    float f2ac;
    char unknown_0x2b0[0x88];
    bool a338;
    bool a339;
    int *T() { return tot; }
    void Update_006EC570(int);
    void DoMonthlySimulation();
};
#pragma code_seg(".text$006EC570")
void Pow_006EC570::DoMonthlySimulation()
{
    f2ac = DAT_00b43d90_006EC570->Get(0x911e117, 0);
    if (++month >= 12)
        month = 0;
    for (int k = 0; k < 10; k++) {
        tot[k] -= h[month].f[k];
        h[month].f[k] = 0;
    }
    if (used > cap && cap > 0)
        ratio = (float)((cap - used) / cap);
    else
        ratio = DAT_00b4a5b0_006EC570;
    for (int k = 0; k < 10; k++)
        tot[k] += h[month].f[k];
    a338 = true;
    a339 = true;
    Update_006EC570(GetX_006EC570());
}
#pragma code_seg()
