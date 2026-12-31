// flags: o1
// MATCH 00933BA6: orig 81 B, ours 81 B; byte-identical
// MATCH 00939623: orig 72 B, ours 72 B; byte-identical
// MATCH 00939690: orig 72 B, ours 72 B; byte-identical
// MATCH 009396D8: orig 55 B, ours 55 B; byte-identical
// NM 00939750: orig 66 B, ours 66 B; store order of vptrs/zero
// MATCH 009446E4: orig 38 B, ours 38 B; byte-identical
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"

struct cPropMapImplD5
{
	cPropMapImplD5();   // 0x00939237
	virtual void p0();
	virtual void p1();
	virtual void p2();
	virtual void p3();
	char unknown_0x04[0x14];
};
struct cIKeyed2D5
{
	virtual void k0();
};
struct Triple { uint32_t a, b, c; };

struct TripleZD38 { uint32_t a, b, c; TripleZD38() : a(0), b(0), c(0) {} };
struct cPropMapKeyed3B : public cPropMapImplD5, public cIKeyed2D5
{
	cPropMapKeyed3B(const Triple *t);
	virtual void p0();
	virtual void p1();
	virtual void p2();
	virtual void p3();
	virtual void k0();
	TripleZD38 v;
};


#pragma code_seg(".text$00939750")
cPropMapKeyed3B::cPropMapKeyed3B(const Triple *t)
{
	v.a = t->a;
	v.b = t->b;
	v.c = t->c;
}

#pragma code_seg()
