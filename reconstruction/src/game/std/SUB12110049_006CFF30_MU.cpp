#include <list>
struct Sa_0760_006CFF30_006CFF30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned c, unsigned i, void *out); };
struct Sb_0760_006CFF30_006CFF30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); };
struct Hold_0760_006CFF30_006CFF30 { Sb_0760_006CFF30_006CFF30 *p; ~Hold_0760_006CFF30_006CFF30(); };
Sa_0760_006CFF30_006CFF30 *__cdecl GetSrv_0760_006CFF30_006CFF30();
extern Sb_0760_006CFF30_006CFF30 *g_alloc_0760_006CFF30_006CFF30;
struct U_0760_006CFF30_006CFF30 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual int Id(); };
struct AR_0760_006CFF30_006CFF30 { U_0760_006CFF30_006CFF30 *p; AR_0760_006CFF30_006CFF30(U_0760_006CFF30_006CFF30 *q) : p(q) { p->AddRef(); } AR_0760_006CFF30_006CFF30(const AR_0760_006CFF30_006CFF30 &o) : p(o.p) { p->AddRef(); } ~AR_0760_006CFF30_006CFF30() { p->Release(); } };
template <class T> struct A_0760_006CFF30_006CFF30 {
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer; typedef T &reference; typedef const T &const_reference;
    typedef unsigned size_type; typedef int difference_type;
    template <class U> struct rebind { typedef A_0760_006CFF30_006CFF30<U> other; };
    A_0760_006CFF30_006CFF30() {} A_0760_006CFF30_006CFF30(const A_0760_006CFF30_006CFF30 &) {} template <class U> A_0760_006CFF30_006CFF30(const A_0760_006CFF30_006CFF30<U> &) {} ~A_0760_006CFF30_006CFF30() {}
    T *allocate(size_type n, const void * = 0) {
        if (!g_alloc_0760_006CFF30_006CFF30)
        {
            Hold_0760_006CFF30_006CFF30 hd;
            hd.p = 0;
            Sa_0760_006CFF30_006CFF30 *s = GetSrv_0760_006CFF30_006CFF30();
            if (s)
                s->Create(0x3ae4bea3, 0x3ae4beab, &hd.p);
            g_alloc_0760_006CFF30_006CFF30 = hd.p;
        }
        return (T *)g_alloc_0760_006CFF30_006CFF30->Alloc(n * sizeof(T));
    }
    void deallocate(pointer p, size_type n);
    size_type max_size() const { return 0x3fffffff; }
    void construct(pointer p, const T &v) { new (p) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const A_0760_006CFF30_006CFF30<T> &, const A_0760_006CFF30_006CFF30<U> &) { return true; }
template <class T, class U> inline bool operator!=(const A_0760_006CFF30_006CFF30<T> &, const A_0760_006CFF30_006CFF30<U> &) { return false; }
typedef std::list<AR_0760_006CFF30_006CFF30, A_0760_006CFF30_006CFF30<AR_0760_006CFF30_006CFF30> > L_0760_006CFF30_006CFF30;
struct Nd_0760_006CFF30_006CFF30 { Nd_0760_006CFF30_006CFF30 *next, *prev; U_0760_006CFF30_006CFF30 *val; };
struct T_0760_006CFF30_006CFF30 {
    char unknown_0x00[0x1c];
    Nd_0760_006CFF30_006CFF30 *list;
    void GetConnectionsOfType(int id, L_0760_006CFF30_006CFF30 *out);
};
#pragma code_seg(".text$006CFF30")
void T_0760_006CFF30_006CFF30::GetConnectionsOfType(int id, L_0760_006CFF30_006CFF30 *out)
{
    out->clear();
    for (Nd_0760_006CFF30_006CFF30 *n = list->next; n != list; n = n->next)
    {
        U_0760_006CFF30_006CFF30 *u = n->val;
        if (u->Id() == id)
            out->push_back(AR_0760_006CFF30_006CFF30(u));
    }
}
#pragma code_seg()
