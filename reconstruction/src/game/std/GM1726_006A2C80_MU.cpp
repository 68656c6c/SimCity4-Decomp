#include <map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#include <vector>
struct Ob_6A2C_006A2C80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void F16(float); };
typedef std::map<unsigned, unsigned short> SM_006A2C80;
struct R_6A2C_006A2C80 { int m0; int p4, p8; std::vector<SM_006A2C80> v; };
struct M_6A2C_006A2C80 { V16 V4 V4 V4 V1 V1 virtual unsigned F30(int, int); V4 V4 virtual R_6A2C_006A2C80* F39(int); };
struct T_6A2C_006A2C80 { char pad_u1[0x3c]; M_6A2C_006A2C80* m3c; char pad_0x40[0x50 - 0x40]; std::map<unsigned, Ob_6A2C_006A2C80*> m50; void F(int k, int a2, char add); };
#pragma code_seg(".text$006A2C80")
void T_6A2C_006A2C80::F(int k, int a2, char add)
{
R_6A2C_006A2C80* r = m3c->F39(k); if (r->m0) { unsigned id = m3c->F30(r->m0, a2); int sum = 0; for (std::vector<SM_006A2C80>::iterator it = r->v.begin(); it != r->v.end(); ++it) { SM_006A2C80::iterator f = it->find(id); if (f != it->end()) sum += (*f).second; } std::map<unsigned, Ob_6A2C_006A2C80*>::iterator f2 = m50.find(id); if (f2 != m50.end()) { Ob_6A2C_006A2C80* o = (*f2).second; o->F16((float)(add ? sum : -sum)); } }
}
#pragma code_seg()
