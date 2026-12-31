#include <map>
struct IDate497_00497570 { unsigned Year() const; unsigned Month() const; };
struct GZDate497_00497570 { void* vp; unsigned code; IDate497_00497570 i; int rc; GZDate497_00497570(); ~GZDate497_00497570(); };
struct SimDate497_00497570 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual unsigned Year();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58();
    virtual unsigned Month(); };
struct Sim497_00497570 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void GetDate(IDate497_00497570& d); virtual void vfn_0x18(); virtual SimDate497_00497570* Cur(); };
struct Curve497_00497570 { float F(float x); };
struct Idx497_00497570 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual int Index(); };
extern Sim497_00497570* DAT_00b43d5c_00497570;
extern Idx497_00497570* DAT_00b43cec_00497570;
typedef std::map<unsigned, Curve497_00497570*> CurveMap_00497570;
struct Obj497_00497570 { char pad[0x24]; CurveMap_00497570 m; float* f30; float GetEconomyModifier(int key); };
#pragma code_seg(".text$00497570")
float Obj497_00497570::GetEconomyModifier(int key)
{
    Sim497_00497570* s = DAT_00b43d5c_00497570;
    GZDate497_00497570 d;
    s->GetDate(d.i);
    SimDate497_00497570* c = s->Cur();
    unsigned months = (c->Year() - d.i.Year()) * 12 - d.i.Month() + c->Month();
    CurveMap_00497570::iterator it = m.find(key);
    if (it == m.end()) it = m.find(0);
    Curve497_00497570* cv = (*it).second;
    float r = cv->F((float)months);
    if (DAT_00b43cec_00497570) r += f30[DAT_00b43cec_00497570->Index()];
    return r;
}
#pragma code_seg()
