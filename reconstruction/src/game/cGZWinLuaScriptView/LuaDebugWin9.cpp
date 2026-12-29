typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
typedef int (*lua_CFunction)(lua_State *L);

struct sDbgCtx { char pad_0xad[0x49]; char flag; char pad_0xad2[2]; int line; };

// cSCLua slots (see LuaThreads.cpp)
class cSCLua : public Fill<4>
{
public:
	virtual lua_State *GetContext() = 0;      // 4
	virtual sDbgCtx *GetUserContext() = 0;          // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0;
	virtual int V10() = 0;
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0;
	virtual int GetTop() = 0;               // 14
	virtual void SetTop(int idx) = 0;       // 15
	virtual void PushValue(int idx) = 0;    // 16
	virtual void Remove(int idx) = 0;       // 17
	virtual void Insert(int idx) = 0;       // 18
	virtual void Pop(int n) = 0;            // 19
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual int Type(int idx) = 0;          // 23
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0;
	virtual void s28() = 0; virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0;
	virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0; virtual void s35() = 0;
	virtual void s36() = 0; virtual void s37() = 0; virtual void s38() = 0; virtual void s39() = 0;
	virtual void s40() = 0; virtual void s41() = 0; virtual void s42() = 0; virtual void s43() = 0;
	virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0; virtual void s47() = 0;
	virtual void PushNil() = 0; virtual void s49() = 0; virtual void s50() = 0;
	virtual void PushString(const char *s) = 0;                    // 51
	virtual void PushCClosure(lua_CFunction fn, int n) = 0;        // 52
	virtual void s53() = 0;
	virtual void PushLightUserData(void *p) = 0;                   // 54
	virtual void *NewUserData(unsigned sz) = 0;                    // 55
	virtual void PushNewTable() = 0;                                   // 56
	virtual void s57() = 0;
	virtual void RawGet(int idx) = 0;                              // 58
	virtual void s59() = 0; virtual void s60() = 0; virtual void s61() = 0; virtual void s62() = 0;
	virtual void s63() = 0; virtual void s64() = 0;
	virtual void RawSet(int idx) = 0;                              // 65
	virtual void s66() = 0; virtual void s67() = 0;
	virtual void SetMetaTable(int idx) = 0;                        // 68
};

inline cSCLua *LuaHostOf(lua_State *L) { return ((cSCLua **)L)[-1]; }

#include "cRZAutoRefCount.h"

struct cWinY : Fill<70> { virtual void s70() = 0; };
struct cIS5 : Fill<5> { virtual cWinY *s5() = 0; };
struct cItem
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
	virtual bool s9(uint32_t, int);
	char pad_0xad[0x38 - 4 - 0x1c + 0x1c - 0x1c + 0x1c];
	uint32_t f1c_dummy;
};
struct Node { Node *next, *prev; cItem data; };
struct cI30
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
	virtual void vfn_0x10(void *, int);
	virtual void v5(); virtual void v6();
	virtual void s7();
	virtual void v8();
	virtual void s9(int *);
};
struct Obj10
{
	cItem *fn8AFE40(uint32_t x);
	cItem *fn8AFE90();
	void fn8AFED0();
	int fn8AFF20(uint32_t x);
	void fn8AFF60();
};

#pragma code_seg(".text$008AFE40")
cItem *Obj10::fn8AFE40(uint32_t x)
{
	for (Node *n = FLD(Node *, 0x150)->next; n != FLD(Node *, 0x150); n = n->next)
	{
		cItem *p = &n->data;
		if (p->s9(x, 0))
			return p;
	}
	return 0;
}

#pragma code_seg(".text$008AFE90")
cItem *Obj10::fn8AFE90()
{
	int idx;
	FLD(cI30 *, 0x130)->s9(&idx);
	int i = 0;
	Node *h = FLD(Node *, 0x150);
	for (Node *n = h->next; n != h; n = n->next, i++)
		if (i == idx)
			return &n->data;
	return 0;
}

#pragma code_seg(".text$008AFED0")
void Obj10::fn8AFED0()
{
	FLD(cI30 *, 0x130)->s7();
	int i = 0;
	for (Node *n = FLD(Node *, 0x150)->next; n != FLD(Node *, 0x150); n = n->next)
		FLD(cI30 *, 0x130)->vfn_0x10((char *)n + 0x1c, i++);
}

#pragma code_seg(".text$008AFF20")
int Obj10::fn8AFF20(uint32_t x)
{
	Node *h = FLD(Node *, 0x150);
	int i = 0;
	for (Node *n = h->next; n != h; n = n->next, i++)
		if (n->data.s9(x, 0))
			return i;
	return -1;
}

#pragma code_seg(".text$008AFF60")
void Obj10::fn8AFF60()
{
	for (Node *n = FLD(Node *, 0x150)->next; n != FLD(Node *, 0x150); n = n->next)
		(*(cIS5 **)((char *)n + 0x44))->s5()->s70();
}
#pragma code_seg()
