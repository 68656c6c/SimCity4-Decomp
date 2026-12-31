#include <deque>
struct K_00668AB0 { int a, b, c; };
struct AL_00668AB0 { void *Alloc_005b9fc0(unsigned n); };
struct FH_00668AB0 { virtual void v0(); virtual void Free(void *p); };
extern FH_00668AB0 *g_00668AB0_tbl[9];
extern "C" void __cdecl free(void *);
template <class T> struct A_00668AB0 {
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef unsigned size_type; typedef int difference_type;
    template <class U> struct rebind { typedef A_00668AB0<U> other; };
    A_00668AB0() {}
    A_00668AB0(const A_00668AB0 &) {}
    template <class U> A_00668AB0(const A_00668AB0<U> &) {}
    T *allocate(size_type n, const void * = 0) { return (T *)((AL_00668AB0 *)0xb62608)->Alloc_005b9fc0(n * sizeof(T)); }
    void deallocate(T *p, size_type) {
        if (p) { unsigned char *q = (unsigned char *)p - 4; unsigned t = q[3]; if (t < 9) g_00668AB0_tbl[t]->Free(q); else free(q); }
    }
    size_type max_size() const { return 0xffffffffu / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};
template class std::deque<K_00668AB0, A_00668AB0<K_00668AB0> >;
// @place 00668AB0 ??1?$deque@UK_00668AB0@@U?$A_00668AB0@UK_00668AB0@@@@@_STL@@QAE@XZ
