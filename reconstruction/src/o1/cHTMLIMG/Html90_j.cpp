// flags: o1
// HTML image-like items: draw helper and Draw variants.
#include "cRZRect.h"
#include "cHTMLElement.h"

template<int N> struct Idx {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template<> struct Fill<0> {};
struct cObjJ;
struct cGfxJ {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual bool BeginState(unsigned flags) = 0;
	virtual void EndState(unsigned flags) = 0;
	virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
	virtual void S20(int handle, const cRZRect *r, const void *p) = 0;
	virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0; virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0; virtual void vfn_0x70() = 0;
	virtual void S29(cObjJ *o, int v, const cRZRect *r, const void *p) = 0;   // slot 0x74
};
struct cObjJ {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
	virtual int S9() = 0;
	virtual int S10() = 0;
	virtual void S11() = 0;
	virtual int S12() = 0;
};
struct cSinkJ : Fill<51> { virtual void S51(int a, int b, int c, int d, int e, int f, int g, const void *h, int i) = 0; };   // slot 0xCC
struct cHTMLDrawContext
{
	bool Test(const cRZRect *area, int flag);   // 0x008FDF3C
	void DocumentRectToScreenRect(const cRZRect *in, cRZRect *out);   // 0x008FDEEC
	void Fn8FDE3F(int a, int b, int *c, int *d);   // 0x008FDE3F (stdcall-like: 4 stack args)
	int pad00[2];
	cGfxJ *gfx;   // +0x08
	char xc[0x24];   // +0x0C ...
	int f30;
	int cursorX;   // +0x34
	int cursorY;   // +0x38
	int f3c;   // +0x3C
	void ScreenRectToDocumentRect(const cRZRect *in, cRZRect *out);   // 0x008FDF8C
};
void Fn8D9020(cGfxJ *g, cObjJ *o, int v, const cRZRect *r, const void *p);   // 0x008D9020 (cdecl)
class cItemJ : public cHTMLElement
{
public:
	virtual void Draw(cHTMLDrawContext *ctx);    // 0x9095E1
	void DrawGivenScreenRect(const cRZRect *r, cHTMLDrawContext *ctx);   // 0x908FD5
protected:
	int pad1C[2];
	cObjJ *obj24;
	int f28;
	int f2c;
	int f30;
	int f34;
	int f38;
	int f3c;
};
struct cSinkJ;
struct sEntK { int a, b, c, d, y, f14; };
class cItemK : public cHTMLElement
{
public:
	virtual void Draw(cHTMLDrawContext *ctx);    // 0x909757
protected:
	int pad1C[2];
	int f24;
	int f28[1];
	int pad2C[2];
	cSinkJ *f34;
	int f38;
	int pad3C[4];
	sEntK *eb, *ee;   // +0x4c
};

#pragma code_seg(".text$00908FD5")
void cItemJ::DrawGivenScreenRect(const cRZRect *r, cHTMLDrawContext *ctx)
{
	if (ctx->gfx->BeginState(0x8010)) {
		if (obj24) {
			if (f2c == obj24->S9() && f30 == obj24->S10())
				ctx->gfx->S29(obj24, obj24->S12(), r, ctx->xc);
			else
				Fn8D9020(ctx->gfx, obj24, obj24->S12(), r, ctx->xc);
		} else
			ctx->gfx->S20(ctx->f3c, r, ctx->xc);
		ctx->gfx->EndState(0x8010);
	}
}
#pragma code_seg(".text$009095E1")
void cItemJ::Draw(cHTMLDrawContext *ctx)
{
	if (!flag9)
		Layout(ctx);
	if (ctx->Test(&area, 0)) {
		cRZRect r;
		ctx->DocumentRectToScreenRect(&area, &r);
		DrawGivenScreenRect(&r, ctx);
	}
}
#pragma code_seg(".text$00909757")
void cItemK::Draw(cHTMLDrawContext *ctx)
{
	if (!flag9)
		Layout(ctx);
	int base = f24;
	sEntK *it = eb;
	sEntK *end = ee;
	if (it != end) {
		do {
			int y = it->y + base;
			int a, b;
			ctx->Fn8FDE3F(it->a, it->b, &a, &b);
			f34->S51(*(int *)((char *)ctx + 8), a, b, y, it->f14, f38, 0x8000000, ctx->xc, 0);
			++it;
		} while (it != end);
	}
}
struct cSubL
{
	bool Layout(cHTMLDrawContext *ctx);   // 0x90962B
	bool AtEnd();   // 0x909A11
};
#define FLD(T, off) (*(T *)((char *)this + (off)))
#pragma code_seg()
