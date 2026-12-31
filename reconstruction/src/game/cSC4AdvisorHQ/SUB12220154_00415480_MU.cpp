// cSC4AdvisorHQ::update_variables (00415480)
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct ICurve_00415480 {
    virtual int QueryInterface(unsigned long, void**);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void SetRange(float, float);
};
struct ICOMDir_00415480 {
    virtual void pv0(); virtual void pv1(); virtual void pv2();
    virtual bool GetClassObject(unsigned long, unsigned long, void*);
};
struct IFund_00415480 {
    virtual void pv0(); virtual void pv1(); virtual void pv2(); virtual void pv3();
    virtual void pv4(); virtual void pv5(); virtual void pv6(); virtual void pv7();
    virtual void pv8(); virtual void pv9();
    virtual float* GetFunding();
};
struct IBudget_00415480 {
    virtual void pv0(); virtual void pv1(); virtual void pv2(); virtual void pv3();
    virtual void pv4(); virtual void pv5(); virtual void pv6(); virtual void pv7();
    virtual void pv8(); virtual void pv9();
    virtual void pv10(); virtual void pv11(); virtual void pv12(); virtual void pv13();
    virtual void pv14(); virtual void pv15(); virtual void pv16(); virtual void pv17();
    virtual void pv18(); virtual void pv19();
    virtual void pv20(); virtual void pv21(); virtual void pv22(); virtual void pv23();
    virtual void pv24(); virtual void pv25(); virtual void pv26(); virtual void pv27();
    virtual IFund_00415480* GetDepartment(unsigned long);
};
struct IScript_00415480 {
    virtual void pv0(); virtual void pv1(); virtual void pv2(); virtual void pv3();
    virtual void pv4(); virtual void pv5(); virtual void pv6(); virtual void pv7();
    virtual void pv8(); virtual void pv9(); virtual void pv10(); virtual void pv11();
    virtual void pv12();
    virtual void SetVar(const char*, double);
    virtual void SetCurve(const char*, double, ICurve_00415480*);
};
struct IHealth_00415480 {
    virtual void pv0(); virtual void pv1(); virtual void pv2(); virtual void pv3();
    virtual void pv4(); virtual void pv5(); virtual void pv6(); virtual void pv7();
    virtual void pv8(); virtual void pv9();
    virtual void pv10(); virtual void pv11(); virtual void pv12(); virtual void pv13();
    virtual void pv14(); virtual void pv15(); virtual void pv16(); virtual void pv17();
    virtual void pv18(); virtual void pv19();
    virtual void pv20(); virtual void pv21(); virtual void pv22(); virtual void pv23();
    virtual void pv24(); virtual void pv25(); virtual void pv26(); virtual void pv27();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual double GetEducation();
    virtual double GetHealth();
    virtual unsigned char GetLifeExpectancy();
    virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98();
    virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8();
    virtual void GetEducationTracts(unsigned*, unsigned*, unsigned*, unsigned*, float*, float*);
    virtual void GetHealthTracts(unsigned*, unsigned*, unsigned*, unsigned*, float*, float*);
};
extern IBudget_00415480* g_pBudget415_00415480;
extern IScript_00415480* g_pScript415_00415480;
extern IHealth_00415480* g_pHealth415_00415480;
extern "C" ICOMDir_00415480* RZGetFramework415_00415480();
// TODO(layout): 0x2c-byte statistics block; the original never fills it before reading two fields
struct HospitalStatistics_00415480 { unsigned capacity; int field_0x04[3]; unsigned treated; int field_0x14[6]; };
struct AdvisorHQ_00415480 {
    void update_occupancy_00415480();
    void update_variables();
};
__forceinline ICurve_00415480** ReleaseAndGet_00415480(ICurve_00415480*& c)
{
    if (c) { ICurve_00415480* t = c; c = 0; t->Release(); }
    return &c;
}
#define SET_CURVE_00415480(T, NAME) \
    RZGetFramework415_00415480()->GetClassObject(0x6a26d049, 0x6a26d050, ReleaseAndGet_00415480(cur)); \
    cur->SetRange((float)T##Max, (float)T##Min); \
    script->SetCurve(NAME, T##Value, cur);
#pragma code_seg(".text$00415480")

void AdvisorHQ_00415480::update_variables()
{
    IBudget_00415480* budget = g_pBudget415_00415480;
    IScript_00415480* script = g_pScript415_00415480;
    IHealth_00415480* health = g_pHealth415_00415480;
    cRZString text;            // never used by the original either: only its buffer is allocated and freed
    HospitalStatistics_00415480 hospitals;
    ICurve_00415480* cur = 0;
    unsigned lowMin, lowMax; float lowValue; unsigned highMin, highMax; float highValue;
    script->SetVar("g_health_funding_p", *budget->GetDepartment(0x9188f42)->GetFunding() * 100.0f);
    script->SetVar("ga_life_exp", health->GetLifeExpectancy());
    script->SetVar("ga_health", health->GetHealth());
    script->SetVar("ga_education", health->GetEducation());
    health->GetHealthTracts(&lowMax, &lowMin, &highMax, &highMin, &lowValue, &highValue);
    SET_CURVE_00415480(low, "l_tract_life_exp_l")
    SET_CURVE_00415480(low, "l_tract_hq_l")
    SET_CURVE_00415480(high, "l_tract_life_exp_h")
    SET_CURVE_00415480(high, "l_tract_hq_h")
    script->SetVar("g_num_treated_patients", hospitals.treated);
    script->SetVar("g_health_capacity", hospitals.capacity);
    script->SetVar("g_education_funding_p", *budget->GetDepartment(0x9188f4c)->GetFunding() * 100.0f);
    health->GetEducationTracts(&lowMax, &lowMin, &highMax, &highMin, &lowValue, &highValue);
    SET_CURVE_00415480(low, "l_tract_eq_l")
    SET_CURVE_00415480(high, "l_tract_eq_h")
    update_occupancy_00415480();
    if (cur)
        cur->Release();
}
#pragma code_seg()
