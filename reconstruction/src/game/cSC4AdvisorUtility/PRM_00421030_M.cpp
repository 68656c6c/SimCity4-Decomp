#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Ref1 { virtual void Get(int, Ref1**); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Set(Ref1*); };
struct GZ1 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Create(unsigned, unsigned, Ref1**); };
extern "C" GZ1* FUN_0090ddf1();
struct Scr1 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void SetD(const char*, double); virtual void SetT(const char*, double, Ref1*); };
struct Pow1 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
  virtual int C1(int); virtual int C0(); virtual void vfn_0x64(); virtual int Poles(); virtual void vfn_0x6c(); virtual int Aged(); virtual void vfn_0x74();
  virtual void Stats(Ref1**, float*, Ref1**, int*);
};
struct Wat1 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual int A(); virtual int G();
      virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
      virtual int H(); virtual int I(); virtual int J(); virtual int K(); virtual int L();
      virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
  virtual void Stats(Ref1**, float*, Ref1**, int*);
};
struct Was1 { V16 V16 V4 V4 V1 V1 virtual int A(); virtual int B(); virtual int C(); virtual int D(); };
extern Pow1* DAT_00b43da0;
extern Wat1* DAT_00b43d94;
extern Scr1* DAT_00b207c0;
extern Was1* DAT_00b43d9c;
extern float DAT_00b07d3c;
__forceinline void Rel1(Ref1*& r) { if (r) { Ref1* t = r; r = 0; t->Release(); } }
__forceinline void Fmt1(Ref1*& text, Ref1*& src) {
  Rel1(text);
  if (src) {
    GZ1* g = FUN_0090ddf1();
    Rel1(text);
    g->Create(0x6a26d049, 0x6a26d050, &text);
    Ref1* tmp = 0;
    src->Get(1, &tmp);
    text->Set(tmp);
    if (tmp) tmp->Release();
  }
}
struct cSC4AdvisorUtility_00421030 { char pad_u1[0xbc]; unsigned mbc; void update_occupant_variables(); };
#pragma code_seg(".text$00421030")
void cSC4AdvisorUtility_00421030::update_occupant_variables()
{
    Was1* ws = DAT_00b43d9c;
    Wat1* wa = DAT_00b43d94;
    Scr1* s = DAT_00b207c0;
    Pow1* pw = DAT_00b43da0;
    Ref1* text = 0;
    s->SetD("g_power_plant_count", (double)pw->C0());
    s->SetD("g_power_plant_count_coal", (double)pw->C1(1));
    s->SetD("g_power_plant_count_gas", (double)pw->C1(3));
    s->SetD("g_power_plant_count_oil", (double)pw->C1(6));
    s->SetD("g_power_plant_count_wind", (double)pw->C1(9));
    s->SetD("g_power_plant_count_solar", (double)pw->C1(7));
    s->SetD("g_power_plant_count_nuclear", (double)pw->C1(5));
    s->SetD("g_power_plant_count_waste", (double)pw->C1(8));
    s->SetD("g_power_plant_count_fusion", (double)pw->C1(2));
    s->SetD("g_aged_power_plant_count", (double)pw->Aged());
    s->SetD("g_power_pole_count", (double)pw->Poles());
    float f = DAT_00b07d3c;
    Ref1* b = 0;
    Ref1* a = 0;
    int age = 0;
    pw->Stats(&a, &f, &b, &age);
    Fmt1(text, a);
    s->SetT("l_power_plant_funding_pl", f * 100.0f, text);
    Fmt1(text, b);
    s->SetT("l_power_plant_age_h", (double)age, text);
    s->SetD("g_water_source_count", (double)wa->A());
    s->SetD("g_water_pipe_count", (double)wa->H());
    s->SetD("g_water_distressed_pipe_count", (double)wa->I());
    s->SetD("g_water_burst_pipe_count", (double)wa->J());
    s->SetD("g_watered_building_count", (double)wa->K());
    s->SetD("g_unwatered_building_count", (double)wa->L());
    s->SetD("g_water_pollution_pump_shutdown_count", (double)wa->G());
    f = DAT_00b07d3c;
    age = 0;
    Rel1(b);
    Rel1(a);
    wa->Stats(&a, &f, &b, &age);
    Fmt1(text, a);
    s->SetT("l_water_building_funding_pl", f * 100.0f, text);
    Fmt1(text, b);
    s->SetT("l_water_building_age_h", (double)age, text);
    s->SetD("g_incinerator_count", (double)ws->A());
    s->SetD("g_waste_to_energy_building_count", (double)ws->B());
    s->SetD("g_water_treatment_plant_count", (double)ws->D());
    s->SetD("g_recycling_center_count", (double)ws->C());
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
