#include <list>
template <class T> struct W_prmw_004F64F0 { T v; W_prmw_004F64F0() {} W_prmw_004F64F0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_004F64F0 &operator=(T x) { v = x; return *this; } };
struct M13Lock_004F64F0 { virtual void s0_004F64F0(); virtual void Lock(); virtual void Unlock(); };
struct M13Guard_004F64F0 { M13Lock_004F64F0* l;
  __forceinline M13Guard_004F64F0(M13Lock_004F64F0* x) : l(x) { l->Lock(); }
  __forceinline ~M13Guard_004F64F0() { l->Unlock(); } };
struct M13Layer_004F64F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void Init(int);
  char pad_u1[0x14]; int m18; int p2[2]; W_prmw_004F64F0<int> m24; W_prmw_004F64F0<int> p3; W_prmw_004F64F0<int> m2c; W_prmw_004F64F0<int> p4;
  M13Layer_004F64F0(); static void* __cdecl operator new(unsigned int); };
struct M13Mgr_004F64F0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void Update_004F64F0(int, int, int, int, int, int);
  char pad_u2[0x40]; M13Lock_004F64F0 lock; char p2[0xc]; std::list<M13Layer_004F64F0*> layers;
  bool CreateLayer(int, int, int, int); };
#pragma code_seg(".text$004F64F0")
struct M13GL_004F64F0 { int u; M13Guard_004F64F0 g; __forceinline M13GL_004F64F0(M13Lock_004F64F0* x) : g(x) {} };
bool M13Mgr_004F64F0::CreateLayer(int a1, int id, int a3, int a4)
{
    M13GL_004F64F0 g(&lock);
    std::list<M13Layer_004F64F0*>::iterator end = layers.end();
    for (std::list<M13Layer_004F64F0*>::iterator it = layers.begin(); it != end; ++it)
        if ((*it)->m18 == id)
            return false;
    M13Layer_004F64F0* l = new M13Layer_004F64F0;
    l->Init(a1);
    l->m18 = id;
    l->m24 = a3;
    l->m2c = a4;
    layers.push_back(l);
    if (l->m24 & 1)
    {
        Update_004F64F0(id, id, 0, 0, 1, 0x7fffffff);
    }
    return true;
}
#pragma code_seg()
