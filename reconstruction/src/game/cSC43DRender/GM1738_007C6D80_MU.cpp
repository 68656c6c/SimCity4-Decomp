//@@block 007C6D80
// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_007C6D80 { T v; W_prmw_007C6D80() {} W_prmw_007C6D80(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_007C6D80 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
struct G135R_007C6D80_007C6D80 { virtual void d0_007C6D80(); virtual void d1_007C6D80(); virtual void Release(); };
int *__cdecl G135G_007257C0_007C6D80(int *a, int *b, int *c, const char *p, int z);
#define private public
#define protected public
#include <list>
inline void Rel(G135R_007C6D80_007C6D80 *p) { if (p) p->Release(); }
struct E7C_007C6D80 { void Rel() { if (p) p->Release(); } char pad_0xad[0x18]; G135R_007C6D80_007C6D80 *p; };
struct G135C_007C6D80_007C6D80 {
	char pad_0xad[0x1d4];
	std::list<E7C_007C6D80> l;
	W_prmw_007C6D80<unsigned> cnt;
	int pad2;
	int z;
	char pad_0xad3[0x1e8 - 0x1e0 - 4];
	int *vb, *ve;
	void F();
};
#pragma code_seg(".text$007C6D80")
void G135C_007C6D80_007C6D80::F()
{
    if (!l.empty())
    {
        std::list<E7C_007C6D80>::iterator e = l.end();
        for (std::list<E7C_007C6D80>::iterator it = l.begin(); it != e; ++it)
            it->Rel();
        l.clear();
        char t;
        int *b = vb;
        ve = G135G_007257C0_007C6D80(ve, ve, b, &t, 0);
        cnt = 0;
        z = 0;
    }
}
#pragma code_seg()
