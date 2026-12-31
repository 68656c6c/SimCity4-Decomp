#include <vector>
#include <algorithm>
struct ES_5CE_005CEC20 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Reset();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void SetPos(const float*); };
struct Eff_5CE_005CEC20 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void vfn_0x08(); virtual int GetId(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void SetName(const char*); virtual void vfn_0x1c(); virtual void SetOn(bool);
    int pad4[2];
    ES_5CE_005CEC20 sub;
    char rest[0x94 - 0x10];
    static void* operator new(unsigned);
    Eff_5CE_005CEC20();
};
struct P_5CE_005CEC20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(float*); };
struct H_5CE_005CEC20 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual P_5CE_005CEC20* GetP(); };
struct G_5CE_005CEC20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual void Add(int, int); };
extern G_5CE_005CEC20* DAT_00b43d10_005CEC20;
struct ConstructionOccupant_005D0890_005CEC20 {
    char unknown_0x00[0x68];
    int m68;
    H_5CE_005CEC20* m6c;
    char pad_0x70[0xc0 - 0x70];
    float xMin, yMin, zMin;
    float xMax, yMax, zMax;
    char pad_0xd8[0x130 - 0xd8];
    std::vector<Eff_5CE_005CEC20*> effects;
    void FUN_005cec20_005D0890();
};
#pragma code_seg(".text$005CEC20")
void ConstructionOccupant_005D0890_005CEC20::FUN_005cec20_005D0890()
{
    float dx = xMax - xMin;
    float dz = zMax - zMin;
    float size = std::max(dx, dz);
    int n;
    if (size < 20.0f)
        n = 1;
    else if (size < 30.0f)
        n = 2;
    else
        n = 3;
    float pos[3];
    m6c->GetP()->GetPos(pos);
    for (int i = 0; i < n; ++i) {
        Eff_5CE_005CEC20* e = new Eff_5CE_005CEC20;
        e->AddRef();
        e->sub.Reset();
        e->sub.SetPos(pos);
        e->SetName("welding_sparks");
        e->SetOn(true);
        effects.push_back(e);
        G_5CE_005CEC20* g = DAT_00b43d10_005CEC20;
        int k = m68;
        g->Add(k, e->GetId());
    }
}
#pragma code_seg()
