// flags: o1
// cRegF83 entry names (names inferred)
#include <string>
#include "gzcom.h"

template<int N> struct IdxF83 {};
template<int N> struct FillF83 : FillF83<N - 1> { virtual void f(IdxF83<N>) = 0; };
template<> struct FillF83<0> {};

void __cdecl RZSTLFree(void *p);   // 0x0090CF63
struct StrNVF83
{
	void *vt;
	char *start;
	char pad_0xad[0xC];
	StrNVF83(const char *s);   // 0x00408480
	StrNVF83 &operator=(const StrNVF83 &o);   // 0x00424380
	~StrNVF83() { if (start) RZSTLFree(start); }
};
struct sNodeF83 { unsigned color; sNodeF83 *parent, *left, *right; unsigned key; };
struct StrF83 { StrF83(); ~StrF83(); char d[0x14]; };   // 0x00578390, 0x00414250
struct cTwoStrF83
{
	unsigned f0;
	StrF83 a, b;
};
struct PairF83
{
	unsigned first;
	cTwoStrF83 second;
	PairF83(const unsigned &k, const cTwoStrF83 &v);   // 0x0092ACCA
};
struct ResF83 { sNodeF83 *it; bool inserted; };
struct TreeHF83
{
	sNodeF83 *header;
	unsigned count;
	unsigned char cmp;
	sNodeF83 *Find(const unsigned &k);       // 0x0098129C
	ResF83 Insert(const PairF83 &v);         // 0x0092AFF1
};
struct sEntF83 { unsigned id; char b[0x14]; char c[1]; };

struct IterF83
{
	sNodeF83 *p;
	IterF83(sNodeF83 *n) : p(n) {}
	IterF83(const IterF83 &o) : p(o.p) {}
};
struct TreeEF83 : TreeHF83
{
	void Erase(IterF83 it);   // 0x0092AC39
};
struct cStrVF83 : FillF83<27>
{
	virtual void Sprintf(const char *fmt, ...) = 0;   // slot 27
};
struct sEnt2F83
{
	unsigned f0;
	StrF83 a;
	StrF83 b;
};

struct cRegF83 : FillF83<8>
{
	virtual void Hook(unsigned id, unsigned z) = 0;   // 8
	char pad_0x4[0x24 - 4];
	TreeEF83 t24;
	char pad_0x30[0x48 - 0x30];
	bool flag48;
	bool Notify(sEntF83 *a, bool flag, void *c);   // 0x00929E54
	bool RegisterCommandParameterInfo(unsigned id, const char *name);   // 0x0092AD10
	bool UnregisterCommand(unsigned id);   // 0x0092AD88
};

#pragma code_seg(".text$0092AD10")
bool cRegF83::RegisterCommandParameterInfo(unsigned id, const char *name)
{
	sNodeF83 *n = t24.Find(id);
	if (n != t24.header) {
		sEnt2F83 *v = (sEnt2F83 *)((char *)n + 0x14);
		if (name && *name) {
			StrNVF83 tmp(name);
			*(StrNVF83 *)&v->b = tmp;
		} else if (flag48) {
			((cStrVF83 *)&v->b)->Sprintf("Format: %s\nOutput: <none>",*(unsigned *)((char *)&v->a + 4));
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$0092AD88")
bool cRegF83::UnregisterCommand(unsigned id)
{
	sNodeF83 *n = t24.Find(id);
	if (n != t24.header) {
		Notify((sEntF83 *)((char *)n + 0x14), false, 0);
		t24.Erase(IterF83(n));
		return true;
	}
	return false;
}

#pragma code_seg()
