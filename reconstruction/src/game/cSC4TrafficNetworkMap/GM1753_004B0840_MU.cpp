#include <list>
#include <hash_map>
#include "gzcom.h"
template <class T> struct W_prmw_004B0840 { T v; W_prmw_004B0840() {} W_prmw_004B0840(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_004B0840 &operator=(T x) { v = x; return *this; } };
struct E_4B_004B0840 { bool f; char unknown_0x01[0x13]; };
struct Val_4B_004B0840 { int a; E_4B_004B0840 e[4]; char unknown_0x54[0xc]; std::list<cIGZUnknown*> l; W_prmw_004B0840<bool> dirty; };
struct Obj_4B_004B0840 { unsigned id; char unknown_0x04[0x50]; Obj_4B_004B0840* next; };
typedef std::hash_map<unsigned, Val_4B_004B0840> HM_4B_004B0840;
struct Own_4B_004B0840 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual Obj_4B_004B0840* GetObjs_004B0840(int, int);
    char unknown_0x04[0x24];
    HM_4B_004B0840 m;
    void UnmarkTrainInCell(cIGZUnknown* p, int a, int b);
    void FUN_004ae850_004B0840(unsigned key, Val_4B_004B0840* v, int z);
};
#pragma code_seg(".text$004B0840")
void Own_4B_004B0840::UnmarkTrainInCell(cIGZUnknown* p, int a, int b)
{
    Obj_4B_004B0840* o = GetObjs_004B0840(a, b);
    if (!o) return;
    HM_4B_004B0840::iterator it;
    do
    {
        it = m.find(o->id);
        if (it != m.end())
        {
            Val_4B_004B0840& v = (*it).second;
            std::list<cIGZUnknown*>& l = v.l;
            std::list<cIGZUnknown*>::iterator li = std::find(l.begin(), l.end(), p);
            if (li != l.end())
            {
                l.erase(li);
                p->Release();
            }
            if (v.l.empty())
            {
                for (int i = 0; i < 4; i++)
                {
                    if (!v.e[i].f)
                        v.dirty = true;
                    v.e[i].f = true;
                }
                if (v.dirty)
                    FUN_004ae850_004B0840((*it).first, &v, 0);
            }
        }
        o = o->next;
    } while (o);
}
#pragma code_seg()
