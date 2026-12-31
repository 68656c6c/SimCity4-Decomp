#include "gzcom.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct IGrid : cIGZUnknown { virtual void Init(float, float); };
struct IGZCOM { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Create(unsigned, unsigned, void**); };
IGZCOM* GZCOM();
struct Pct { float v; Pct(); };
struct IVars {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void Set(const char*, double); virtual void Set2(const char*, double, IGrid*); };
struct IPopObj {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual int Get(); };
struct ICEC { V64 V4 virtual IPopObj* Pop(); };
struct IX28 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void F(unsigned); };
struct I78 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual Pct Get(); };
struct I7c {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Get(bool*, int*, int*); };
struct I70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual unsigned char Crime(); virtual unsigned Committed(); virtual void Get(bool*, int*, int*); };
struct Ic0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void Set(unsigned, int); };
struct I98 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual Pct Strike();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual int Inmates(); virtual int Criminals();
    virtual void vfn_0x80(); virtual void vfn_0x84();
    virtual int Arrests(); };
struct Ia4 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual Pct School(); virtual Pct Health(); };
extern IVars* g_b207c0;
extern Ic0* g_b43dc0;
extern IX28* g_b43d64;
extern I78* g_b43d78;
extern ICEC* g_b43cec;
extern I7c* g_b43d7c;
extern I70* g_b43d70;
extern I98* g_b43d98;
extern Ia4* g_b43da4;
struct cSC4AdvisorSafety { void update_occupant_variables(); void update_variables(); };
#pragma code_seg(".text$004166B0")
void cSC4AdvisorSafety::update_variables()
{
    IVars* v = g_b207c0;
    Ic0* sim = g_b43dc0;
    IGrid* sp = 0;
    g_b43d64->F(0x28f55a9f);
    v->Set("g_fire_strike_chance", g_b43d78->Get().v * 100.0f);
    v->Set("g_population", (double)g_b43cec->Pop()->Get());
    int w = 0, h = 0;
    bool b = false;
    IGZCOM* gz = GZCOM();
    if (sp) { IGrid* t = sp; sp = 0; t->Release(); }
    gz->Create(0x6a26d049, 0x6a26d050, (void**)&sp);
    g_b43d7c->Get(&b, &w, &h);
    sp->Init((float)w, (float)h);
    v->Set2("l_flammability_h", (double)b, sp);
    float cr = (float)g_b43d70->Crime();
    v->Set("ga_crime", cr);
    sim->Set(0xaa662693, (int)cr);
    gz = GZCOM();
    if (sp) { IGrid* t = sp; sp = 0; t->Release(); }
    gz->Create(0x6a26d049, 0x6a26d050, (void**)&sp);
    g_b43d70->Get(&b, &w, &h);
    sp->Init((float)w, (float)h);
    v->Set2("l_crime_h", (double)b, sp);
    v->Set("g_inmate_count", (double)g_b43d98->Inmates());
    v->Set("g_criminal_count", (double)g_b43d98->Criminals());
    v->Set("g_crime_commited_count", (double)g_b43d70->Committed());
    v->Set("g_arrest_count", (double)g_b43d98->Arrests());
    v->Set("g_police_strike_chance", g_b43d98->Strike().v * 100.0f);
    v->Set("g_school_strike_chance", g_b43da4->School().v * 100.0f);
    v->Set("g_health_strike_chance", g_b43da4->Health().v * 100.0f);
    update_occupant_variables();
    if (sp) sp->Release();
}
#pragma code_seg()





