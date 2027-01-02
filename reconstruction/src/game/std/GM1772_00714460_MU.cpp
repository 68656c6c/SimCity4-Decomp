#include <hash_map>
#include <list>
struct I71_00714460 { virtual void vfn_0x00(); virtual void AddRef(); };
typedef std::hash_map<unsigned long, I71_00714460*> HM71_00714460;
struct Alloc71_00714460 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(unsigned n); };
struct Fw71_00714460 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool GetSvc(unsigned a, unsigned b, Alloc71_00714460** out); };
Fw71_00714460* __cdecl RZGetFramework_8793ec_00714460();
struct SP71_00714460 { Alloc71_00714460* p; void Reset_411870(); };
extern Alloc71_00714460* g_b207e4_00714460;
inline Alloc71_00714460 *GetAlloc71_00714460()
{
    if (!g_b207e4_00714460) {
        SP71_00714460 sp;
        sp.p = 0;
        Fw71_00714460* fw = RZGetFramework_8793ec_00714460();
        if (fw)
            fw->GetSvc(0x3ae4bea3, 0x3ae4beab, &sp.p);
        g_b207e4_00714460 = sp.p;
        sp.Reset_411870();
    }
    return g_b207e4_00714460;
}
template <class T> struct GAl71_00714460 {
  typedef T value_type; typedef T* pointer; typedef const T* const_pointer; typedef T& reference; typedef const T& const_reference;
  typedef size_t size_type; typedef ptrdiff_t difference_type;
  template <class U> struct rebind { typedef GAl71_00714460<U> other; };
  GAl71_00714460() {} GAl71_00714460(const GAl71_00714460 &) {} template <class U> GAl71_00714460(const GAl71_00714460<U> &) {}
  T *allocate(size_t n, const void * = 0) { return (T *)GetAlloc71_00714460()->Alloc(n * sizeof(T)); }
  void deallocate(T *p, size_t);
  size_t max_size() const { return size_t(-1) / sizeof(T); }
  void construct(T *p, const T &v) { new (p) T(v); } void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const GAl71_00714460<T>&, const GAl71_00714460<U>&) { return true; }
template <class T, class U> inline bool operator!=(const GAl71_00714460<T>&, const GAl71_00714460<U>&) { return false; }
typedef std::list<I71_00714460*, GAl71_00714460<I71_00714460*> > List71_00714460;
struct LX71_00714460 : List71_00714460 { void Clear_413E60(); };
struct AM71_00714460 { char p[0x70c]; HM71_00714460 map; void GetTransitSwitches(List71_00714460* out); };
#pragma code_seg(".text$00714460")
void AM71_00714460::GetTransitSwitches(List71_00714460* out)
{
    static_cast<LX71_00714460 *>(out)->Clear_413E60();
    for (HM71_00714460::iterator it = map.begin(); it != map.end(); ++it)
    {
        (*it).second->AddRef();
        out->push_back((*it).second);
    }
}
#pragma code_seg()
