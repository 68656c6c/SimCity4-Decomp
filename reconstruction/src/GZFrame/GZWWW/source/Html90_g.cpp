// flags: o1
// HTML item destructor bodies / hit tests (vtable pointers written raw so no vtables are needed).
#include <new>
#include <vector>
#include "cRZRect.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"
typedef unsigned int u32;
void RZSTLFree(void *p);   // 0x90CF63
#define FLD(T, off) (*(T *)((char *)this + (off)))
struct cRelF90 { virtual void v0(); virtual void v1(); virtual void Rel(); };
struct cStrF90 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual ~cStrF90() {} };   // a heap cRZString-like object: only its deleting destructor is used

struct cItemA
{
	void Dtor();   // 0x908289
	cItemA *SDel(unsigned f);   // 0x908551
	u32 field_0x00; char unknown_0x04[0x18]; u32 field_0x1c; u32 field_0x20; cRelF90 *field_0x24; cStrF90 *field_0x28;
};
#pragma code_seg(".text$00908289")
void cItemA::Dtor()
{
	cRelF90 *pa = field_0x24;
	field_0x00 = 0xace188;
	field_0x1c = 0xace174;
	field_0x20 = 0xace170;
	if (pa) {
		pa->Rel();
		field_0x24 = 0;
	}
	cStrF90 *&b = field_0x28;
	if (b) {
		delete b;
		b = 0;
	}
	field_0x00 = 0xacd504;
}
#pragma code_seg(".text$00908551")
cItemA *cItemA::SDel(unsigned f)
{
	Dtor();
	if (f & 1)
		operator delete(this);
	return this;
}
#pragma code_seg(".text$009083E7")
int cHTMLContainerElement::HitTest(cHTMLElement **hit, int x, int y)
{
	if (!area.Contains(x, y))
		return 0;
	cHTMLElement **end = children.end();
	for (cHTMLElement **it = children.begin(); it != end; ++it) {
		int r = (*it)->HitTest(hit, x, y);
		if (r == 2)
			return 2;
		if (r == 1) {
			*hit = this;
			return IsLeaf() ? 2 : 1;
		}
	}
	return 0;
}
struct sRectF90 { cRZRect r; int a, b; };
class cItemB : public cHTMLElement
{
public:
	virtual int HitTest(cHTMLElement **hit, int x, int y);   // 0x9085E0
	char unknown_0x1c[0x30];
	sRectF90 *rb, *re;
};
#pragma code_seg(".text$009085E0")
int cItemB::HitTest(cHTMLElement **hit, int x, int y)
{
	if (!area.Contains(x, y))
		return 0;
	sRectF90 *end = re;
	for (sRectF90 *p = rb; p != end; ++p) {
		if (p->r.Contains(x, y)) {
			if (IsLeaf()) {
				*hit = this;
				return 2;
			}
			return 1;
		}
	}
	return 0;
}
struct cContRaw { void Base(int id); void BaseDtor(); };   // 0x8FECBD, 0x9086B7
struct cDocRaw
{
	cDocRaw *Ctor(int a, int b, int c);   // 0x908811
	void Dtor();   // 0x908856
	cDocRaw *SDel(unsigned f);   // 0x908978
};
#pragma code_seg(".text$00908811")
cDocRaw *cDocRaw::Ctor(int a, int b, int c)
{
	((cContRaw *)this)->Base(0);
	volatile u32 *q = (volatile u32 *)((char *)this + 0x28);
	*q = 0xace158;
	FLD(u32, 0x2c) = 0;
	FLD(u32, 0x3c) = 0;
	FLD(int, 0x30) = a;
	FLD(int, 0x34) = b;
	FLD(int, 0x38) = c;
	FLD(u32, 0) = 0xace2c0;
	*q = 0xace2bc;
	FLD(char, 0x40) = 0;
	return this;
}
#pragma code_seg(".text$00908856")
void cDocRaw::Dtor()
{
	void *p = FLD(void *, 0x2c);
	FLD(u32, 0) = 0xace2c0;
	FLD(u32, 0x28) = 0xace2bc;
	if (p) {
		operator delete(p);
		FLD(void *, 0x2c) = 0;
	}
	cRelF90 *q = FLD(cRelF90 *, 0x3c);
	if (q)
		q->Rel();
	((cContRaw *)this)->BaseDtor();
}
#pragma code_seg(".text$00908978")
cDocRaw *cDocRaw::SDel(unsigned f)
{
	Dtor();
	if (f & 1)
		operator delete(this);
	return this;
}
struct sStrDtorF90 { ~sStrDtorF90(); };   // 0x414250
struct cItemC
{
	void Dtor();   // 0x90891E
	cItemC *SDel(unsigned f);   // 0x908994
	u32 field_0x00; char unknown_0x04[0x18]; u32 field_0x1c; char unknown_0x20[0x14]; cRelF90 *field_0x34; char unknown_0x38[0x14];
	void *field_0x4c;
};
#pragma code_seg(".text$0090891E")
void cItemC::Dtor()
{
	cRelF90 *a = field_0x34;
	field_0x00 = 0xace300;
	field_0x1c = 0xace2ec;
	if (a) {
		a->Rel();
		field_0x34 = 0;
	}
	void *m = field_0x4c;
	if (m)
		RZSTLFree(m);
	((sStrDtorF90 *)((char *)this + 0x20))->~sStrDtorF90();
	field_0x00 = 0xacd504;
}
#pragma code_seg(".text$00908994")
cItemC *cItemC::SDel(unsigned f)
{
	Dtor();
	if (f & 1)
		operator delete(this);
	return this;
}
#pragma code_seg()
