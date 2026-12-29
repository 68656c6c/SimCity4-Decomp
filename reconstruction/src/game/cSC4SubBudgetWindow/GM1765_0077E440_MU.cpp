// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_0077E440 { T v; W_prmw_0077E440() {} W_prmw_0077E440(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0077E440 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 0077E440
#include <vector>
void __cdecl operator delete[](void*);
struct G991_IUnk_0077E440 { virtual void v0_0077E440(); virtual void v1_0077E440(); virtual void Release(); };
struct G991_SI_0077E440 { int a[4]; };
struct G991_VecS_0077E440 { G991_SI_0077E440* f; G991_SI_0077E440* l; G991_SI_0077E440* e; G991_SI_0077E440* erase(G991_SI_0077E440* a, G991_SI_0077E440* b); __forceinline void clear() { erase(f, l); } };
struct G991_VecR_0077E440 { int* f; int* l; int* e; int* erase(int* a, int* b); __forceinline void clear() { erase(f, l); } };
struct G991_VecQ_0077E440 { short* f; short* l; short* e; short* erase(short* a, short* b); __forceinline void clear() { erase(f, l); } };
struct G991_Win_0077E440 {
    virtual void v0_0077E440(); virtual void v1_0077E440(); virtual void v2_0077E440();
    int m4; W_prmw_0077E440<bool> m8; G991_IUnk_0077E440* m0c; G991_IUnk_0077E440* m10; char pad_0xad14[0x18];
    G991_VecS_0077E440 v2c; G991_VecS_0077E440 v38; G991_VecR_0077E440 v44; G991_VecQ_0077E440 v50; std::vector<std::pair<int,int> > v5c; G991_VecS_0077E440 v68; std::vector<unsigned> v74;
    char pad_0xad80[0x24]; void* pa4; void* pa8;
    unsigned char on_shutdown(int);
};
#pragma code_seg(".text$0077E440")
unsigned char G991_Win_0077E440::on_shutdown(int)
{
    if (m8)
    {
        m8 = false;
        v2c.clear();
        v38.clear();
        v44.clear();
        v50.clear();
        v5c.clear();
        v68.clear();
        v74.clear();
        if (pa4)
        {
            operator delete[](pa4);
        }
        if (pa8)
        {
            operator delete[](pa8);
        }
        pa4 = 0;
        v1_0077E440();
        if (m0c)
        {
            G991_IUnk_0077E440* rn_23 = m0c;
            m0c = 0;
            rn_23->Release();
        }
        if (m10)
        {
            G991_IUnk_0077E440* p = m10;
            m10 = 0;
            G991_IUnk_0077E440* c_3 = p;
            c_3->Release();
        }
        v2_0077E440();
    }
    return true;
}
#pragma code_seg()
