// flags: o1
#include <string>
#include "cRZString.h"
struct cElemF90
{
	cRZString s;
	int a, b, c, d;
	char e, f;
	cElemF90 &operator=(const cElemF90 &o);
	~cElemF90() {}
};
struct VecF90 { cElemF90 *vb, *ve; };
struct sStrF90 { void *vp; std::string s; unsigned rc; sStrF90(); sStrF90(const sStrF90 &o, unsigned pos = 0, unsigned cnt = (unsigned)-1); sStrF90 &operator=(const sStrF90 &o); };
struct cSinkF90 { virtual void v0(); virtual void Add(void *item); };
#define FLD(T, off) (*(T *)((char *)this + (off)))
struct cViewF90 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
	virtual void V16(void *p, cRZString *s) = 0;
	char pad[0x10];
	void *p14;
	char act;
	char pad_0x19[0x2c - 0x19];
	cIGZUnknown *p2c;
	cIGZUnknown *p30;
	char pad_0x34[0x130 - 0x34];
	cElemF90 e130;
	char pad_0x158[0x15c - 0x158];
	VecF90 v;
	bool SetBase(const cRZString &s);
	bool Init(cIGZUnknown *a, cIGZUnknown *b, const cRZString &s);
	void Update();
	bool FindAttribute(const char *name, void *out, bool flag);
	void EndTagX(const char *a, const char *b);   // 0x8FF7FD
	bool ParseAREA(cSinkF90 *sink);
	bool ParseBASE();
	bool ParseHR(cSinkF90 *sink);
	bool ParseImage(cSinkF90 *sink);
	bool ParseLINK();
	bool ParseMETA();
};
struct sKeyF90 { void *vp; std::string s; unsigned rc; sKeyF90(const char *p); };   // 0x408480
struct ItF90 { void *n; void *c; ItF90(void *a, void *b) : n(a), c(b) {} ItF90(const ItF90 &o) : n(o.n), c(o.c) {} };
struct cTreeF90 { void *Find(const sKeyF90 &k); void Erase(ItF90 it); };  // 0x8FEAD9, 0x9001C9
#pragma code_seg(".text$009002C9")
cElemF90 &cElemF90::operator=(const cElemF90 &o)
{
	s = o.s;
	a = o.a;
	b = o.b;
	c = o.c;
	d = o.d;
	e = o.e;
	f = o.f;
	return *this;
}
#pragma code_seg(".text$0090072C")
bool cViewF90::FindAttribute(const char *name, void *out, bool flag)
{
	cTreeF90 *tree;
	void *n;
	{
		sKeyF90 key(name);
		tree = (cTreeF90 *)((char *)this + 0x114);
		n = tree->Find(key);
	}
	if (n) {
		*(sStrF90 *)out = *(sStrF90 *)((char *)n + 0x18);
		if (flag)
			tree->Erase(ItF90(n, tree));
		return true;
	}
	((sStrF90 *)out)->s.erase(0, std::string::npos);
	return false;
}
#pragma code_seg(".text$00900E5F")
void cViewF90::Update()
{
	VecF90 *p = &v;
	if (p->vb != p->ve) {
		e130 = v.ve[-1];
		--p->ve;
		p->ve->~cElemF90();
	}
}
#pragma code_seg()
