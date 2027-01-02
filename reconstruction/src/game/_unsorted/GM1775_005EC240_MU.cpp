#include <vector>
struct E5Unk_005EC240 { virtual bool QI_005EC240(unsigned long, void**); virtual unsigned long AddRef(); virtual unsigned long Release();
    virtual void vfn_0x0c();
    virtual void Set(int); };
struct E5Sink_005EC240 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void Remove(unsigned long); };
void* __cdecl E5_memmove_005EC240(void*, const void*, unsigned int);
void __cdecl E5_del_005EC240(void*);
struct E5It_005EC240 { unsigned long* p;
  __forceinline E5It_005EC240(unsigned long* q) : p(q) {}
  __forceinline E5It_005EC240(const E5It_005EC240& o) : p(o.p) {} };
__forceinline unsigned long* E5Erase_005EC240(E5It_005EC240 first, E5It_005EC240 last, E5It_005EC240 end)
{
  if (last.p == end.p) return first.p;
  int n = (char*)end.p - (char*)last.p;
  return (unsigned long*)((char*)E5_memmove_005EC240(first.p, last.p, n) + n);
}
struct V5_005EC240 : std::vector<unsigned long> {
  void EraseAll() { _M_finish = E5Erase_005EC240(E5It_005EC240(_M_start), E5It_005EC240(_M_finish), E5It_005EC240(_M_finish)); }
};
struct E5Obj_005EC240 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30();
  virtual void A(int); virtual void vfn_0x38(); virtual void B(int);
  short m4; short m6; E5Unk_005EC240* m8; E5Unk_005EC240** mc; V5_005EC240 m10; E5Sink_005EC240* m1c; int p[3]; unsigned char m2c;
  void RemoveModelsFromRenderer_005EC240();
  void RemoveAll();
};
#pragma code_seg(".text$005EC240")
void E5Obj_005EC240::RemoveAll()
{
    if (m2c & 2)
        RemoveModelsFromRenderer_005EC240();
    if (m6 != 0)
    {
        m8->Set(0);
        m8->Release();
        m8 = 0;
        int i = 0;
        int n = m6 - 1;
        for (; i < n; i++)
        {
            mc[i]->Set(0);
            mc[i]->Release();
        }
        E5_del_005EC240(mc);
        mc = 0;
        m6 = 0;
    }
    if (!m10.empty())
    {
        for (unsigned i = 0; i < m10.size(); i++)
            m1c->Remove(m10[i]);
        m10.EraseAll();
    }
    A(0);
    B(0);
}
#pragma code_seg()
