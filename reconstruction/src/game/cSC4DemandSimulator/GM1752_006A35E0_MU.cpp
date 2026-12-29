//@@block 006A35E0
#include <vector>
extern "C" void *__cdecl F90CF54_006A35E0(unsigned n);
struct Nd_006A35E0 { char c; char pad_u1[3]; Nd_006A35E0 *parent, *left, *right; };
struct Nd2_006A35E0 { char c; char pad_u2[3]; Nd2_006A35E0 *parent, *left, *right; char pad_0x10[0x28 - 0x10]; };
void __stdcall F464130(int a, int *b);
struct Z6A_006A35E0 { virtual void z0(); };
struct B1_006A35E0 { virtual void b0_006A35E0(); };
struct B2_006A35E0 { virtual void c0_006A35E0(); };
struct M_006A35E0_006A35E0 { Nd_006A35E0 *h; int n; M_006A35E0_006A35E0() : h(0) { h = (Nd_006A35E0 *)F90CF54_006A35E0(0x18); n = 0; h->c = 0; h->parent = 0; h->left = h; h->right = h; } };
struct M2_006A35E0_006A35E0 { Nd2_006A35E0 *h; int n; M2_006A35E0_006A35E0() : h(0) { h = (Nd2_006A35E0 *)F90CF54_006A35E0(0x28); n = 0; h->c = 0; h->parent = 0; h->left = h; h->right = h; } };
struct LN_006A35E0_006A35E0 { LN_006A35E0_006A35E0 *next, *prev; };
struct L3_006A35E0_006A35E0 { LN_006A35E0_006A35E0 *head_006A35E0; LN_006A35E0_006A35E0 *Alloc_411B60_006A35E0(int a, int b); L3_006A35E0_006A35E0() { head_006A35E0 = 0; LN_006A35E0_006A35E0 *n = Alloc_411B60_006A35E0(1, 0); n->next = n; n->prev = n; head_006A35E0 = n; } };
struct FV_006A35E0_006A35E0 : std::vector<float> { void F464130(unsigned n, const float &v); };
struct C6A35E0_006A35E0 : public Z6A_006A35E0, public B1_006A35E0, public B2_006A35E0 {
    char f0c_006A35E0, f0d_006A35E0; int f10, f14, f18; M_006A35E0_006A35E0 m1c; int f24; M_006A35E0_006A35E0 m28; int f30;
    int f34, f38, f3c_006A35E0, f40, f44_006A35E0, f48_006A35E0, f4c_006A35E0; M_006A35E0_006A35E0 m50; int f58; M2_006A35E0_006A35E0 m5c;
    char pad_0x64[0x98 - 0x64];
    L3_006A35E0_006A35E0 l98, l9c; int fa0_006A35E0, fa4_006A35E0, fa8_006A35E0, fac_006A35E0, fb0_006A35E0, fb4_006A35E0, fb8_006A35E0; FV_006A35E0_006A35E0 fbc; int fc8, fcc; float fd0; int fd4; float fd8;
    C6A35E0_006A35E0();
};
#pragma code_seg(".text$006A35E0")
C6A35E0_006A35E0::C6A35E0_006A35E0() : f0c_006A35E0(0), f0d_006A35E0(0), f10(0), f34(0), f38(0), f3c_006A35E0(0), f40(0), f44_006A35E0(0), f48_006A35E0(0), f4c_006A35E0(0), fa0_006A35E0(0), fa4_006A35E0(0), fa8_006A35E0(0), fac_006A35E0(0), fb0_006A35E0(0), fb4_006A35E0(0), fb8_006A35E0(0x5a)
{
    fc8 = 0x3f800000; fcc = 0x40000000; fd0 = 20.0f; fd4 = 0x3dcccccd; fd8 = 20.0f;
    f18 = 0; f14 = 3;
    float t = 0;
    fbc.F464130(0xd, t);
}
#pragma code_seg()


