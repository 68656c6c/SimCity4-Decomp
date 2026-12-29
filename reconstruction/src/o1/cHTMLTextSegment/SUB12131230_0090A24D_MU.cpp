// flags: o1
// NM 0090A24D cLineLayout_0090A24D::Flush: orig 258 B, ours 258 B, 16 diff lines; register allocation (same size)
// NM 0090C443 cGimexLoad::LoadWith_0090A24D: orig 300 B, ours 293 B, 29 diff lines; register allocation / cdq-idiv shape
// NM 0091479D SetCmdLineModulePath: orig 659 B, ours 664 B, 25 diff lines; string temp lifetimes and tail merging
// NM 00908B04 FindFont: orig 418 B, ours 465 B, 28 diff lines; original tail-merges the three fallback paths, ours duplicates them (11% big)
// NM 00910BD3 SpecSplit: orig 581 B, ours 548 B, 23 diff lines; loop shape differs (6% short)
// NM 00914C70 Tokenize: orig 420 B, ours 430 B, 29 diff lines; register allocation
// NM 00908CA6 cHtmlItem58::cHtmlItem58: orig 599 B, ours 575 B, 19 diff lines; entity loop temp lifetimes (4% short)
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"

// ---- cHtmlParserView_0090A24D model (names inferred) ----
#define FLD_0090A24D(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx4_0090A24D {};
template <int N> struct Fill4_0090A24D : Fill4_0090A24D<N - 1> { virtual void f(Idx4_0090A24D<N>) = 0; };
template <> struct Fill4_0090A24D<0> {};

// ---- vcall_0090A24D helpers (work/d7/prelude.txt) ----
template <int N> struct Idx_0090A24D {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_0090A24D<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R_0090A24D> struct VT0_0090A24D : Fill<O / 4> { virtual R_0090A24D s() = 0; };
template <int O, class R_0090A24D, class A> struct VT1_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A) = 0; };
template <int O, class R_0090A24D, class A, class B> struct VT2_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B) = 0; };
template <int O, class R_0090A24D, class A, class B, class C> struct VT3_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D> struct VT4_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D, class E> struct VT5_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D, E) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D> struct VT6_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D, E, F_0090A24D) = 0; };
template <int O, class R_0090A24D> __forceinline R_0090A24D vcall_0090A24D(void *o) { return ((VT0_0090A24D<O, R_0090A24D> *)o)->s(); }
template <int O, class R_0090A24D, class A> __forceinline R_0090A24D vcall_0090A24D(void *o, A a) { return ((VT1_0090A24D<O, R_0090A24D, A> *)o)->s(a); }
template <int O, class R_0090A24D, class A, class B> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b) { return ((VT2_0090A24D<O, R_0090A24D, A, B> *)o)->s(a, b); }
template <int O, class R_0090A24D, class A, class B, class C> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c) { return ((VT3_0090A24D<O, R_0090A24D, A, B, C> *)o)->s(a, b, c); }
template <int O, class R_0090A24D, class A, class B, class C, class D> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d) { return ((VT4_0090A24D<O, R_0090A24D, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R_0090A24D, class A, class B, class C, class D, class E> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d, E e) { return ((VT5_0090A24D<O, R_0090A24D, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d, E e, F_0090A24D f) { return ((VT6_0090A24D<O, R_0090A24D, A, B, C, D, E, F_0090A24D> *)o)->s(a, b, c, d, e, f); }
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D> struct VT7_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D, E, F_0090A24D, G_0090A24D) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H> struct VT8_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D, E, F_0090A24D, G_0090A24D, H) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H, class I> struct VT9_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D, E, F_0090A24D, G_0090A24D, H, I) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d, E e, F_0090A24D f, G_0090A24D g) { return ((VT7_0090A24D<O, R_0090A24D, A, B, C, D, E, F_0090A24D, G_0090A24D> *)o)->s(a, b, c, d, e, f, g); }
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d, E e, F_0090A24D f, G_0090A24D g, H h) { return ((VT8_0090A24D<O, R_0090A24D, A, B, C, D, E, F_0090A24D, G_0090A24D, H> *)o)->s(a, b, c, d, e, f, g, h); }
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H, class I> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d, E e, F_0090A24D f, G_0090A24D g, H h, I i) { return ((VT9_0090A24D<O, R_0090A24D, A, B, C, D, E, F_0090A24D, G_0090A24D, H, I> *)o)->s(a, b, c, d, e, f, g, h, i); }
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H, class I, class J_0090A24D> struct VT10_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D, E, F_0090A24D, G_0090A24D, H, I, J_0090A24D) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H, class I, class J_0090A24D, class K_0090A24D> struct VT11_0090A24D : Fill<O / 4> { virtual R_0090A24D s(A, B, C, D, E, F_0090A24D, G_0090A24D, H, I, J_0090A24D, K_0090A24D) = 0; };
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H, class I, class J_0090A24D> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d, E e, F_0090A24D f, G_0090A24D g, H h, I i, J_0090A24D j) { return ((VT10_0090A24D<O, R_0090A24D, A, B, C, D, E, F_0090A24D, G_0090A24D, H, I, J_0090A24D> *)o)->s(a, b, c, d, e, f, g, h, i, j); }
template <int O, class R_0090A24D, class A, class B, class C, class D, class E, class F_0090A24D, class G_0090A24D, class H, class I, class J_0090A24D, class K_0090A24D> __forceinline R_0090A24D vcall_0090A24D(void *o, A a, B b, C c, D d, E e, F_0090A24D f, G_0090A24D g, H h, I i, J_0090A24D j, K_0090A24D k) { return ((VT11_0090A24D<O, R_0090A24D, A, B, C, D, E, F_0090A24D, G_0090A24D, H, I, J_0090A24D, K_0090A24D> *)o)->s(a, b, c, d, e, f, g, h, i, j, k); }


#define AT(t, p, o) (*(t *)((char *)(p) + (o)))


struct sRectD4_0090A24D { int l, t, r, b; };
struct cHtmlCtxD4_0090A24D { void ToScreen(const sRectD4_0090A24D *in, sRectD4_0090A24D *out); };   // 0x8FDF8C
struct cHtmlItemM_0090A24D { void Merge(const sRectD4_0090A24D *r); };   // 0x9084A0
struct sLineRec_0090A24D { sRectD4_0090A24D rc; int start; int len; };
struct sLineVec_0090A24D { void Push(const sLineRec_0090A24D *r); };   // 0x90A216
int F90A8F5_0090A24D(void *strobj, int n);   // cdecl

struct cLineLayout_0090A24D
{
	bool Flush(cHtmlCtxD4_0090A24D *ctx);
	char pad_0xad[0x40];
};

#pragma code_seg(".text$0090A24D")
bool cLineLayout_0090A24D::Flush(cHtmlCtxD4_0090A24D *ctx)
{
    {
        int w2;
        {
            unsigned total = FLD_0090A24D(int, 0xc) - FLD_0090A24D(int, 8);
            int a = vcall_0090A24D<0x98, int>(FLD_0090A24D(void *, 0x18));
            int oy = AT(int, ctx, 0x30) - a;
            int ox = AT(int, ctx, 0x34);
            char *text = (char *)(FLD_0090A24D(int, 0x28) + FLD_0090A24D(int, 8));
            int n = FLD_0090A24D(int, 0x2c);
            {
                sLineRec_0090A24D rec;
                int p;
                uint32_t c_107;
                while (n > 0)
                {
                    void * a_257 = &FLD_0090A24D(char, 4);
                    p = F90A8F5_0090A24D(a_257, n);
                    if (text[p] != 0x20)
                    {
                        break;
                    }
                    uint32_t c_273 = n;
                    c_107 = c_273;
                    n = p;
                }
                int w1 = vcall_0090A24D<0xc0, int>(FLD_0090A24D(void *, 0x18), text, n);
                {
                    if (n == FLD_0090A24D(int, 0x2c))
                    {
                        w2 = w1;
                    }
                    else
                    {
                        char * c_218 = text;
                        w2 = vcall_0090A24D<0xc0, int>(FLD_0090A24D(void *, 0x18), c_218, FLD_0090A24D(int, 0x2c));
                    }
                    cHtmlCtxD4_0090A24D * c_17 = ctx;
                    AT(int, c_17, 0x34) += w2;
                }
                int top = AT(int, ctx, 0x38);
                sRectD4_0090A24D r1;
                r1.l = ox;
                r1.t = oy + top;
                r1.r = w1 + ox;
                r1.b = AT(int, ctx, 0x2c) + top;
                sRectD4_0090A24D r2;
                sRectD4_0090A24D c_65 = r2;
                sRectD4_0090A24D * a_81 = &r2;
                ctx->ToScreen(&r1, a_81);
                sRectD4_0090A24D c_2 = r2;
                {
                    const sRectD4_0090A24D * a_183 = &r2;
                    ((cHtmlItemM_0090A24D *)((char *)this - 0x1c))->Merge(a_183);
                }
                {
                    rec.rc = r2;
                    rec.start = FLD_0090A24D(int, 0x28);
                    rec.len = FLD_0090A24D(int, 0x2c);
                    sLineRec_0090A24D c_274 = rec;
                    const sLineRec_0090A24D * a_286 = &rec;
                    ((sLineVec_0090A24D *)&FLD_0090A24D(char, 0x30))->Push(a_286);
                }
            }
            FLD_0090A24D(int, 0x28) += FLD_0090A24D(int, 0x2c);
            if (FLD_0090A24D(unsigned, 0x28) >= total)
            {
                FLD_0090A24D(char, -0x13) = 1;
                return true;
            }
        }
    }
    return false;
}



#pragma code_seg()
// submitted: noratheexplora
