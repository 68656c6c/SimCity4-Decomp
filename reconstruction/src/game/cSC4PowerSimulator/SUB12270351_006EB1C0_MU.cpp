struct cISCPropertyHolder_006EB1C0;
class cISC4Occupant_006EB1C0 {
public:
    virtual void vfn_0x00_006EB1C0(); virtual void vfn_0x04_006EB1C0(); virtual void vfn_0x08_006EB1C0();
    virtual void vfn_0x0c_006EB1C0(); virtual void vfn_0x10_006EB1C0(); virtual void vfn_0x14_006EB1C0();
    virtual cISCPropertyHolder_006EB1C0* AsPropertyHolder();
};
struct SC4Percentage_006EB1C0 {
    float value;
    SC4Percentage_006EB1C0(float v) : value(v) {}
    operator float() const { return value; }
};
#define V4_006EB1C0(n) virtual void v##n##0(); virtual void v##n##4(); virtual void v##n##8(); virtual void v##n##c();
class cSC4PowerSimulator_006EB1C0 {
public:
    V4_006EB1C0(0) V4_006EB1C0(1) V4_006EB1C0(2) V4_006EB1C0(3) V4_006EB1C0(4) V4_006EB1C0(5) V4_006EB1C0(6) V4_006EB1C0(7) V4_006EB1C0(8) V4_006EB1C0(9) V4_006EB1C0(a)
    virtual void vb0_006EB1C0();
    virtual SC4Percentage_006EB1C0 GetCurrentPlantEfficiencyPercent_006EB1C0(cISC4Occupant_006EB1C0* occupant);   // +0xb4
    unsigned long GetCurrentPowerProduced(cISC4Occupant_006EB1C0* occupant);
};
bool __cdecl GetPropertyValue_006EB1C0(cISCPropertyHolder_006EB1C0* holder, unsigned long id, unsigned long& value);   // 0x5FD480
#pragma code_seg(".text$006EB1C0")
unsigned long cSC4PowerSimulator_006EB1C0::GetCurrentPowerProduced(cISC4Occupant_006EB1C0* occupant)
{
    unsigned long power = 0;
    if (occupant) {
        cISCPropertyHolder_006EB1C0* holder = occupant->AsPropertyHolder();
        if (GetPropertyValue_006EB1C0(holder, 0x27812852, power))
            power = (unsigned long)(power * (float)GetCurrentPlantEfficiencyPercent_006EB1C0(occupant));
    }
    return power;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
