struct Sa_00659500 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void vfn_0x10();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct Sb_00659500 { virtual void a0(); virtual void a1(); virtual void vfn_0x08(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_00659500 { Sb_00659500 *p; void F00411870_00659500(); };
Sa_00659500 *__cdecl GetSrv_8793EC_00659500();
extern Sb_00659500 *g_B207E4_00659500;
#define GETALLOC_00659500() if (!g_B207E4_00659500) { Hold_00659500 h; h.p = 0; Sa_00659500 *s = GetSrv_8793EC_00659500(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &h.p); g_B207E4_00659500 = h.p; h.F00411870_00659500(); }
void *RZSTLAlloc(unsigned size);
#include <list>
#include "SC4MessageIDs.h"
#include <stddef.h>
#include <new>
template <class T> class A659_00659500
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef A659_00659500<U> other; };
	A659_00659500() {}
	A659_00659500(const A659_00659500 &) {}
	template <class U> A659_00659500(const A659_00659500<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void * = 0) { return (T *)RZSTLAlloc(n * sizeof(T)); }
	void deallocate(T *p, size_type) { }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const A659_00659500<T> &, const A659_00659500<U> &) { return true; }
template <class T, class U> inline bool operator!=(const A659_00659500<T> &, const A659_00659500<U> &) { return false; }
struct Rr_00659500 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void u1(); virtual void vfn_0x38();
    virtual void Set(unsigned a, int b); };
struct Qa_00659500 { virtual void a0(); virtual void a1(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void Set(unsigned f);
    virtual void vfn_0x2c();
    virtual unsigned Flags();
    virtual void eA0(); virtual void eA1(); virtual void eA2(); virtual void eA3();
    virtual void eB0(); virtual void eB1(); virtual void eB2(); virtual void eB3();
    virtual void eC0(); virtual void eC1(); virtual void eC2(); virtual void eC3();
    virtual void eD0(); virtual void eD1(); virtual void eD2(); virtual void eD3();
    virtual void fA0(); virtual void fA1(); virtual void fA2(); virtual void fA3();
    virtual void fB0(); virtual void fB1(); virtual void fB2(); virtual void fB3();
    virtual void fC0(); virtual void fC1(); virtual void fC2(); virtual void fC3();
    virtual void fD0(); virtual void fD1(); virtual void fD2(); virtual void fD3();
    virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
    virtual Rr_00659500 *GetR();
    virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0();
    virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc(); virtual void vfn_0xe0();
    virtual void vfn_0xe4();
    virtual void Two(int a, int b); };
struct U { virtual bool QI(unsigned iid, void *out); virtual void u1(); virtual void Release(); };
struct Nd_00659500 { Nd_00659500 *next, *prev; U *val; };
struct Ls_00659500 { Nd_00659500 *h; void Dtor_00413e60_00659500();
    __forceinline Ls_00659500() : h(0) { GETALLOC_00659500(); Nd_00659500 *t = (Nd_00659500 *)g_B207E4_00659500->Alloc(0xc); t->next = t; t->prev = t; h = t; }
    __forceinline ~Ls_00659500() { Dtor_00413e60_00659500(); Nd_00659500 *p = h; GETALLOC_00659500(); g_B207E4_00659500->Free(p); } };
struct V2_00659500 { int x, y; };
struct O3_00659500 {
    virtual void oaA0(); virtual void oaA1(); virtual void oaA2(); virtual void oaA3();
    virtual void oaB0(); virtual void oaB1(); virtual void oaB2(); virtual void oaB3();
    virtual void oaC0(); virtual void oaC1(); virtual void oaC2(); virtual void oaC3();
    virtual void oaD0(); virtual void oaD1(); virtual void oaD2(); virtual void oaD3();
    virtual void obA0(); virtual void obA1(); virtual void obA2(); virtual void obA3();
    virtual void obB0(); virtual void obB1(); virtual void obB2(); virtual void obB3();
    virtual void obC0(); virtual void obC1(); virtual void obC2(); virtual void obC3();
    virtual void obD0(); virtual void obD1(); virtual void obD2(); virtual void obD3();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
    virtual void Find(Ls_00659500 *l, V2_00659500 *a, V2_00659500 *b, int id, int n); };
extern O3_00659500 *g_B43D0C_00659500;
struct Th_00659500 { int pad[4]; std::list<Qa_00659500 *, A659_00659500<Qa_00659500 *> > lst; void F(int p1, int p2); };
#pragma code_seg(".text$00659500")
void Th_00659500::F(int p1, int p2)
{
    V2_00659500 pr;
    pr.x = p1;
    pr.y = p2;
    Ls_00659500 l;
    g_B43D0C_00659500->Find(&l, &pr, &pr, 0, -1);
    Nd_00659500 *e = l.h;
    for (Nd_00659500 *n = e->next; n != e; n = n->next)
    {
        U *u = n->val;
        Qa_00659500 *qq = 0;
        if (u->QI(0xa821ef94, &qq))
        {
            unsigned f = qq->Flags();
            if ((f & 0x1f4f) && !(f & 0x200000))
            {
                qq->Set(0x4000);
                qq->Two(1, 0x40);
                qq->GetR()->Set(kSC4MessageChangeOccupant, 0);
                lst.push_back(qq);
            }
            else
                qq->Release();
        }
        u->Release();
    }
}
#pragma code_seg()
