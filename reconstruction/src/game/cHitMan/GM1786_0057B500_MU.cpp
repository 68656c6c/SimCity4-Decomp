//@@block 0057B500
#include <list>
#include <stddef.h>
#include <new>
struct Sa_X_0057B500 { virtual void s0_0057B500(); virtual void s1(); virtual void s2(); virtual void s3_0057B500(); virtual void s4_0057B500();
    virtual int Create(unsigned clsid, unsigned iid, void *out); };
struct W_X_0057B500 { virtual void v0_0057B500(); virtual void v1_0057B500(); virtual void v2_0057B500(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct Hold_X_0057B500 { W_X_0057B500 *p; ~Hold_X_0057B500(); };
Sa_X_0057B500 *__cdecl GetSrv_8793EC_0057B500();
extern W_X_0057B500 *g_B207E4_0057B500;
inline W_X_0057B500 *GetW_X_0057B500()
{
    if (g_B207E4_0057B500 == 0)
    {
        Hold_X_0057B500 h;
        h.p = 0;
        Sa_X_0057B500 *s = GetSrv_8793EC_0057B500();
        if (s != 0)
            s->Create(0x3ae4bea3, 0x3ae4beab, &h);
        g_B207E4_0057B500 = h.p;
    }
    return g_B207E4_0057B500;
}
template <class T> class A57B_0057B500
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef A57B_0057B500<U> other; };
	A57B_0057B500() {}
	A57B_0057B500(const A57B_0057B500 &) {}
	template <class U> A57B_0057B500(const A57B_0057B500<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void * = 0) { return (T *)GetW_X_0057B500()->Alloc(n * sizeof(T)); }
	void deallocate(T *p, size_type) { GetW_X_0057B500()->Free(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const A57B_0057B500<T> &, const A57B_0057B500<U> &) { return true; }
template <class T, class U> inline bool operator!=(const A57B_0057B500<T> &, const A57B_0057B500<U> &) { return false; }
struct It_X_0057B500 { virtual void v0_0057B500(); virtual void v1_0057B500(); virtual void Rls(); };
typedef std::list<It_X_0057B500 *, A57B_0057B500<It_X_0057B500 *> > L_X_0057B500;
struct SB_0057B500 { int a; int b; SB_0057B500(int x, int y) { a = x; b = y; } };
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct S_X_0057B500 { V16 V16 V4 V4 virtual void Q(L_X_0057B500 *l, SB_0057B500 *a, SB_0057B500 *b, int c, int d); };
extern S_X_0057B500 *g_B43D0C_0057B500;
struct T8_X_0057B500 { void F57ab20(It_X_0057B500 *); };
struct T_X_0057B500 { int pad[16]; int f40; bool Go(int a, int b); };
#pragma code_seg(".text$0057B500")
bool T_X_0057B500::Go(int a, int b)
{
    bool r = false;
    L_X_0057B500 l;
    SB_0057B500 p(a, b), q(a, b);
    g_B43D0C_0057B500->Q(&l, &p, &q, f40, -1);
    for (L_X_0057B500::iterator it = l.begin(); it != l.end(); ++it)
    {
        It_X_0057B500 *v = *it;
        ((T8_X_0057B500 *)((char *)this - 8))->F57ab20(v);
        v->Rls();
        r = true;
    }
    return r;
}
#pragma code_seg()
