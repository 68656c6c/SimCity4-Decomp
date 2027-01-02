#include <list>
struct Sa_0760_006D0760 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned c, unsigned i, void *out); };
struct Sb_0760_006D0760 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); };
struct Hold_0760_006D0760 { Sb_0760_006D0760 *p; ~Hold_0760_006D0760(); };
Sa_0760_006D0760 *__cdecl GetSrv_0760_006D0760();
extern Sb_0760_006D0760 *g_alloc_0760_006D0760;
struct U_0760_006D0760 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual int Id(); };
struct AR_0760_006D0760 { U_0760_006D0760 *p; AR_0760_006D0760(U_0760_006D0760 *q) : p(q) { p->AddRef(); } AR_0760_006D0760(const AR_0760_006D0760 &o) : p(o.p) { p->AddRef(); } ~AR_0760_006D0760() { p->Release(); } };
template <class T> struct A_0760_006D0760 {
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer; typedef T &reference; typedef const T &const_reference;
    typedef unsigned size_type; typedef int difference_type;
    template <class U> struct rebind { typedef A_0760_006D0760<U> other; };
    A_0760_006D0760() {} A_0760_006D0760(const A_0760_006D0760 &) {} template <class U> A_0760_006D0760(const A_0760_006D0760<U> &) {} ~A_0760_006D0760() {}
    T *allocate(size_type n, const void * = 0) {
        if (!g_alloc_0760_006D0760)
        {
            Hold_0760_006D0760 hd;
            hd.p = 0;
            Sa_0760_006D0760 *s = GetSrv_0760_006D0760();
            if (s)
                s->Create(0x3ae4bea3, 0x3ae4beab, &hd.p);
            g_alloc_0760_006D0760 = hd.p;
        }
        return (T *)g_alloc_0760_006D0760->Alloc(n * sizeof(T));
    }
    void deallocate(pointer p, size_type n);
    size_type max_size() const { return 0x3fffffff; }
    void construct(pointer p, const T &v) { new (p) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const A_0760_006D0760<T> &, const A_0760_006D0760<U> &) { return true; }
template <class T, class U> inline bool operator!=(const A_0760_006D0760<T> &, const A_0760_006D0760<U> &) { return false; }
typedef std::list<AR_0760_006D0760, A_0760_006D0760<AR_0760_006D0760> > L_0760_006D0760;
struct Nd_0760_006D0760 { Nd_0760_006D0760 *next, *prev; U_0760_006D0760 *val; };
struct T_0760_006D0760 {
    char unknown_0x00[0x20];
    Nd_0760_006D0760 *list;
    void FindDeals(int id, L_0760_006D0760 *out);
};
#pragma code_seg(".text$006D0760")
void T_0760_006D0760::FindDeals(int id, L_0760_006D0760 *out)
{
    out->clear();
    for (Nd_0760_006D0760 *n = list->next; n != list; n = n->next)
    {
        U_0760_006D0760 *u = n->val;
        if (u->Id() == id)
            out->push_back(AR_0760_006D0760(u));
    }
}
#pragma code_seg()




