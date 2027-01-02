#include "cIGZCOM.h"
#include "cISC4AdviceSubject.h"
#include "cISC4AdvisorSystem.h"

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" cIGZCOM *FUN_0090ddf1();
struct Pow1 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
  virtual int C1(int); virtual int C0(); virtual void vfn_0x64(); virtual int Poles(); virtual void vfn_0x6c(); virtual int Aged(); virtual void vfn_0x74();
  virtual void Stats(cIGZUnknown **, float*, cIGZUnknown **, int*);
};
struct Wat1 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual int A(); virtual int G();
      virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
      virtual int H(); virtual int I(); virtual int J(); virtual int K(); virtual int L();
      virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
  virtual void Stats(cIGZUnknown **, float*, cIGZUnknown **, int*);
};
struct Was1 { V16 V16 V4 V4 V1 V1 virtual int A(); virtual int B(); virtual int C(); virtual int D(); };
extern Pow1* DAT_00b43da0;
extern Wat1* DAT_00b43d94;
extern cISC4AdvisorSystem *gAdvisorSystem;   // 0x00B207C0
extern Was1* DAT_00b43d9c;
extern float DAT_00b07d3c;
template <class T> __forceinline void Rel1(T *&r) { if (r) { T *t = r; r = 0; t->Release(); } }
__forceinline void Fmt1(cISC4AdviceSubject *&text, cIGZUnknown *&src) {
  Rel1(text);
  if (src) {
    cIGZCOM *g = FUN_0090ddf1();
    Rel1(text);
    g->GetClassObject(0x6A26D049, 0x6A26D050, (void **)&text);
    cIGZUnknown *tmp = 0;
    src->QueryInterface(1, (void **)&tmp);
    text->SetObject(tmp);
    if (tmp) tmp->Release();
  }
}
struct cSC4AdvisorUtility_00421030 { char pad_u1[0xbc]; unsigned mbc; void update_occupant_variables(); };
#pragma code_seg(".text$00421030")
void cSC4AdvisorUtility_00421030::update_occupant_variables()
{
    Was1* ws = DAT_00b43d9c;
    Wat1* wa = DAT_00b43d94;
    cISC4AdvisorSystem *s = gAdvisorSystem;
    Pow1* pw = DAT_00b43da0;
    cISC4AdviceSubject *text = 0;
    s->SetGlobalValue("g_power_plant_count", (double)pw->C0());
    s->SetGlobalValue("g_power_plant_count_coal", (double)pw->C1(1));
    s->SetGlobalValue("g_power_plant_count_gas", (double)pw->C1(3));
    s->SetGlobalValue("g_power_plant_count_oil", (double)pw->C1(6));
    s->SetGlobalValue("g_power_plant_count_wind", (double)pw->C1(9));
    s->SetGlobalValue("g_power_plant_count_solar", (double)pw->C1(7));
    s->SetGlobalValue("g_power_plant_count_nuclear", (double)pw->C1(5));
    s->SetGlobalValue("g_power_plant_count_waste", (double)pw->C1(8));
    s->SetGlobalValue("g_power_plant_count_fusion", (double)pw->C1(2));
    s->SetGlobalValue("g_aged_power_plant_count", (double)pw->Aged());
    s->SetGlobalValue("g_power_pole_count", (double)pw->Poles());
    float f = DAT_00b07d3c;
    cIGZUnknown *b = 0;
    cIGZUnknown *a = 0;
    int age = 0;
    pw->Stats(&a, &f, &b, &age);
    Fmt1(text, a);
    s->SetLocalValue("l_power_plant_funding_pl", f * 100.0f, text);
    Fmt1(text, b);
    s->SetLocalValue("l_power_plant_age_h", (double)age, text);
    s->SetGlobalValue("g_water_source_count", (double)wa->A());
    s->SetGlobalValue("g_water_pipe_count", (double)wa->H());
    s->SetGlobalValue("g_water_distressed_pipe_count", (double)wa->I());
    s->SetGlobalValue("g_water_burst_pipe_count", (double)wa->J());
    s->SetGlobalValue("g_watered_building_count", (double)wa->K());
    s->SetGlobalValue("g_unwatered_building_count", (double)wa->L());
    s->SetGlobalValue("g_water_pollution_pump_shutdown_count", (double)wa->G());
    f = DAT_00b07d3c;
    age = 0;
    Rel1(b);
    Rel1(a);
    wa->Stats(&a, &f, &b, &age);
    Fmt1(text, a);
    s->SetLocalValue("l_water_building_funding_pl", f * 100.0f, text);
    Fmt1(text, b);
    s->SetLocalValue("l_water_building_age_h", (double)age, text);
    s->SetGlobalValue("g_incinerator_count", (double)ws->A());
    s->SetGlobalValue("g_waste_to_energy_building_count", (double)ws->B());
    s->SetGlobalValue("g_water_treatment_plant_count", (double)ws->D());
    s->SetGlobalValue("g_recycling_center_count", (double)ws->C());
    mbc &= ~3u;
    if (a)
    {
        a->Release();
    }
    if (b)
    {
        b->Release();
    }
    if (text)
    {
        text->Release();
    }
}
#pragma code_seg()
