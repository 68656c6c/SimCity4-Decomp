// @place 00614D00 ?_M_insert_overflow@?$vector@GU?$A1316_00614D00_00614D00@G@@@_STL@@IAEXPAGABGABU__true_type@2@I_N@Z
#include <vector>
struct L1316_00614D00_00614D00 { virtual void vfn_0x0(); virtual void Lock(); virtual void Unlock(); };
struct P1316_00614D00_00614D00 { void *Alloc_005B9FC0(unsigned n); };
extern char DAT_00b62698_00614D00[];
extern P1316_00614D00_00614D00 DAT_00b626a0_00614D00;
template <class T> struct A1316_00614D00_00614D00 {
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef size_t size_type; typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef A1316_00614D00_00614D00<U> other; };
    A1316_00614D00_00614D00() {}
    template <class U> A1316_00614D00_00614D00(const A1316_00614D00_00614D00<U> &) {}
    T *allocate(size_type n, const void * = 0) {
        ((L1316_00614D00_00614D00 *)DAT_00b62698_00614D00)->Lock();
        T *p = (T *)DAT_00b626a0_00614D00.Alloc_005B9FC0(n * sizeof(T));
        ((L1316_00614D00_00614D00 *)DAT_00b62698_00614D00)->Unlock();
        return p; }
    void deallocate(T *p, size_type n);
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
};
template <class T, class U> inline bool operator==(const A1316_00614D00_00614D00<T> &, const A1316_00614D00_00614D00<U> &) { return true; }
template <class T, class U> inline bool operator!=(const A1316_00614D00_00614D00<T> &, const A1316_00614D00_00614D00<U> &) { return false; }
template class std::vector<unsigned short, A1316_00614D00_00614D00<unsigned short> >;

#pragma code_seg(".text$00614D00")
#pragma code_seg()




