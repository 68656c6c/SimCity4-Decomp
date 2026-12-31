#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

template <int N> struct Idx_008B30B0 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_008B30B0<N>) = 0; };
template <> struct Fill<0> {};
#include <new>
void RZSTLFree_008B30B0(void *);
struct sStrP_008B30B0 { void *vp; char *b; char *e; char *c; uint32_t rc; sStrP_008B30B0(const char *p); };   // 0x00408480
struct NodeS_008B30B0 { NodeS_008B30B0 *next, *prev; cRZString v; };
struct LIt_008B30B0 { NodeS_008B30B0 *n; LIt_008B30B0(NodeS_008B30B0 *x) : n(x) {} cRZString &operator*() const { return n->v; } cRZString *operator->() const { return &n->v; } };
struct LS_008B30B0 { NodeS_008B30B0 *head; LIt_008B30B0 begin() const { return LIt_008B30B0(head->next); } bool empty() const { return head->next == head; } };
void F8B28B0_008B30B0(cRZString *s);
struct cHost8B30B0_008B30B0 : Fill<0x128 / 4>
{
	virtual void Out_008B30B0(const cRZString *s) = 0;   // +0x128
	char pad_0x4[0x138 - 4];
	int f138;
	char pad_0x13c[0x150 - 0x13c];
	LS_008B30B0 l150;
	void Fn8B30B0();
};
#pragma code_seg(".text$008B30B0")
void cHost8B30B0_008B30B0::Fn8B30B0()
{
	cRZString path;
	if (l150.empty())
	{
		sStrP_008B30B0 lit_008B30B0((const char *)0xa8dcd4);
		char *p = lit_008B30B0.b;
		path.assign(p, lit_008B30B0.e);
		if (p)
			RZSTLFree_008B30B0(p);
	}
	else
	{
		path = *l150.begin();
		F8B28B0_008B30B0(&path);
	}
	cRZString msg;
	msg.Sprintf((const char *)0xac8b08, f138, path.c_str());
	Out_008B30B0(&msg);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
