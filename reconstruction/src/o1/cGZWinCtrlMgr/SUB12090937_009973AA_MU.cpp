// flags: o1
// NM 00996453 ImeComposition: orig 411 B; reads IME composition strings and attributes
// NM 009969DD ImeWndProc: orig 798 B; IME message switch (names inferred)
// NM 009973AA InitPalette: orig 562 B; registers 22 colour entries
// NM 00997A30 Shutdown: orig 293 B; releases four hash tables and the listener list
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
#define AT(t, p, o) (*(t *)((char *)(p) + (o)))

template <int N> struct Idx_009973AA {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009973AA<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R_009973AA> struct VT0_009973AA : Fill<O / 4> { virtual R_009973AA s() = 0; };
template <int O, class R_009973AA, class A> struct VT1_009973AA : Fill<O / 4> { virtual R_009973AA s(A) = 0; };
template <int O, class R_009973AA, class A, class B> struct VT2_009973AA : Fill<O / 4> { virtual R_009973AA s(A, B) = 0; };
template <int O, class R_009973AA, class A, class B, class C> struct VT3_009973AA : Fill<O / 4> { virtual R_009973AA s(A, B, C) = 0; };
template <int O, class R_009973AA, class A, class B, class C, class D> struct VT4_009973AA : Fill<O / 4> { virtual R_009973AA s(A, B, C, D) = 0; };
template <int O, class R_009973AA, class A, class B, class C, class D, class E> struct VT5_009973AA : Fill<O / 4> { virtual R_009973AA s(A, B, C, D, E) = 0; };
template <int O, class R_009973AA, class A, class B, class C, class D, class E, class F_009973AA> struct VT6_009973AA : Fill<O / 4> { virtual R_009973AA s(A, B, C, D, E, F_009973AA) = 0; };
template <int O, class R_009973AA> __forceinline R_009973AA vcall_009973AA(void *o) { return ((VT0_009973AA<O, R_009973AA> *)o)->s(); }
template <int O, class R_009973AA, class A> __forceinline R_009973AA vcall_009973AA(void *o, A a) { return ((VT1_009973AA<O, R_009973AA, A> *)o)->s(a); }
template <int O, class R_009973AA, class A, class B> __forceinline R_009973AA vcall_009973AA(void *o, A a, B b) { return ((VT2_009973AA<O, R_009973AA, A, B> *)o)->s(a, b); }
template <int O, class R_009973AA, class A, class B, class C> __forceinline R_009973AA vcall_009973AA(void *o, A a, B b, C c) { return ((VT3_009973AA<O, R_009973AA, A, B, C> *)o)->s(a, b, c); }
template <int O, class R_009973AA, class A, class B, class C, class D> __forceinline R_009973AA vcall_009973AA(void *o, A a, B b, C c, D d) { return ((VT4_009973AA<O, R_009973AA, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R_009973AA, class A, class B, class C, class D, class E> __forceinline R_009973AA vcall_009973AA(void *o, A a, B b, C c, D d, E e) { return ((VT5_009973AA<O, R_009973AA, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R_009973AA, class A, class B, class C, class D, class E, class F_009973AA> __forceinline R_009973AA vcall_009973AA(void *o, A a, B b, C c, D d, E e, F_009973AA f) { return ((VT6_009973AA<O, R_009973AA, A, B, C, D, E, F_009973AA> *)o)->s(a, b, c, d, e, f); }
struct SvcG_009973AA { void *p; SvcG_009973AA(); ~SvcG_009973AA(); };   // 0x00449560 / 0x004495C0
struct FinderPtr_009973AA { void *p; FinderPtr_009973AA(); ~FinderPtr_009973AA(); };   // 0x004EDFD0 / 0x004EDF00

struct ImeH_009973AA
{ char pad_0x0[0x20]; uint8_t f_0x20; 
	bool f9969DD_009973AA(void *hwnd, unsigned msg, unsigned wp, int lp, bool *handled);
	void f997A30_009973AA();
	bool f9973AA();
};

struct cIRefU_009973AA { virtual void qi_009973AA() = 0; virtual void addref_009973AA() = 0; virtual void Release() = 0; };
struct RefHold_009973AA
{
    cIRefU_009973AA *p;
    RefHold_009973AA(void *q);   // 0x004F20C0
    ~RefHold_009973AA() { if (p) p->Release(); }
};
struct cAutoRefH_009973AA { void Assign(const RefHold_009973AA &r); };   // 0x00997392
class cIPalette_009973AA : public Fill<0x84 / 4>
{
public:
    virtual void SetColor(uint32_t id, int r, int g, int b) = 0;
};
#pragma code_seg(".text$009973AA")
bool ImeH_009973AA::f9973AA()
{
    if (f_0x20)
        return true;
    f_0x20 = 1;
    SvcG_009973AA sg;
    ((cAutoRefH_009973AA *)((char *)this + 0x24))->Assign(RefHold_009973AA(sg.p));
    FinderPtr_009973AA fp;
    ((cAutoRefH_009973AA *)((char *)this + 0x28))->Assign(RefHold_009973AA(fp.p));
    cIPalette_009973AA *pal = (cIPalette_009973AA *)((char *)this + 0x1c);
    pal->SetColor(0x68963f7d, 0x0, 0x0, 0x0);
    pal->SetColor(0x28963fc5, 0x80, 0x0, 0x0);
    pal->SetColor(0xa8963f82, 0x0, 0x80, 0x0);
    pal->SetColor(0x48963f84, 0x80, 0x80, 0x40);
    pal->SetColor(0x68963f8a, 0x0, 0x0, 0x80);
    pal->SetColor(0xa8963f8c, 0x80, 0x0, 0x80);
    pal->SetColor(0x68963f8f, 0x0, 0x80, 0x80);
    pal->SetColor(0x08963f91, 0x80, 0x80, 0x80);
    pal->SetColor(0x28963f93, 0xc0, 0xc0, 0xc0);
    pal->SetColor(0xe8963f95, 0xff, 0x0, 0x0);
    pal->SetColor(0x28963f98, 0x0, 0xff, 0x0);
    pal->SetColor(0xe8963f9a, 0xff, 0xff, 0x0);
    pal->SetColor(0xc8963fa2, 0x0, 0x0, 0xff);
    pal->SetColor(0x08963fa5, 0x0, 0xff, 0xff);
    pal->SetColor(0x28963fa8, 0xff, 0xff, 0xff);
    pal->SetColor(0x88963fab, 0x40, 0x40, 0x40);
    pal->SetColor(0xa8963fad, 0x40, 0x40, 0x40);
    pal->SetColor(0x08963faf, 0xc0, 0xc0, 0xc0);
    pal->SetColor(0xa8963fb2, 0xff, 0xff, 0xff);
    pal->SetColor(0x88963fb4, 0xc0, 0xc0, 0xc0);
    pal->SetColor(0x08963fb9, 0xa0, 0xa0, 0xa0);
    pal->SetColor(0x28963fbc, 0xff, 0xff, 0xff);
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
