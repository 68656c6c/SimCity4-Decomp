#include <vector>
struct BE990_007E4050 { int id; bool v; BE990_007E4050() {} BE990_007E4050(const BE990_007E4050& o) : id(o.id), v(o.v) {} };
struct IE990_007E4050 { int id; int v; IE990_007E4050() {} IE990_007E4050(const IE990_007E4050& o) : id(o.id), v(o.v) {} };
struct FE990_007E4050 { int id; float v; };
template<class T> struct Vec990_007E4050 {
  T* b; T* f; T* e;
  void push_back_ni(const T& x);
};
struct Out990_007E4050 { std::vector<BE990_007E4050> bools; std::vector<IE990_007E4050> ints; Vec990_007E4050<FE990_007E4050> floats; };
struct Name990_007E4050 { int a; int id; int GetID() const { return id; } };
struct Reg990_007E4050 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int f12(int); virtual int f13(int); virtual int f14(int); };
bool ParseBool990_007E4050(void*);
int ParseInt990_007E4050(void*);
float ParseFloat990_007E4050(void*);
#pragma code_seg(".text$007E4050")
bool F_7E4050_007E4050(Reg990_007E4050* reg, Out990_007E4050* out, Name990_007E4050* name, void* val)
{
    int id = reg->f12(name->GetID());
    if (id >= 0)
    {
        BE990_007E4050 e;
        e.id = id;
        e.v = ParseBool990_007E4050(val);
        out->bools.push_back(e);
        return true;
    }
    id = reg->f13(name->GetID());
    if (id >= 0)
    {
        IE990_007E4050 e;
        e.id = id;
        e.v = ParseInt990_007E4050(val);
        out->ints.push_back(e);
        return true;
    }
    id = reg->f14(name->GetID());
    if (id >= 0)
    {
        FE990_007E4050 e;
        e.id = id;
        e.v = ParseFloat990_007E4050(val);
        out->floats.push_back_ni(e);
        return true;
    }
    return false;
}
#pragma code_seg()
