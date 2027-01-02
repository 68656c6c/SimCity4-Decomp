// flags: o1
// HTML item layout/draw slots (ids 0x16 and 0x05).
#include "cRZRect.h"
#include "cHTMLElement.h"

template<int N> struct Idx {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template<> struct Fill<0> {};
struct cDevI : Fill<108> { virtual int MakeColor(int r, int g, int b) = 0; };   // slot 0x1B0
struct cGfxI {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual bool BeginState(unsigned flags) = 0;
	virtual void EndState(unsigned flags) = 0;
	virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
	virtual void DrawLine(int x1, int y1, int x2, int y2, int color, int flag) = 0;   // slot 0x70
};
struct cHTMLDrawContext
{
	void Op116(int x);   // 0x008FE116
	void RenderLineElements(int x);   // 0x008FE1BB
	void DocumentRectToScreenRect(const cRZRect *in, cRZRect *out);   // 0x008FDEEC
	void ScreenRectToDocumentRect(const cRZRect *in, cRZRect *out);   // 0x008FDF8C
	cDevI *dev;
	int pad04;
	cGfxI *gfx;   // +0x08
	int pad0C[10];
	int cursorX;   // +0x34
	int cursorY;   // +0x38
	int pad3C;
	int left;      // +0x40
	int pad44;
	int right;     // +0x48
};
class cHtmlItem16 : public cHTMLElement
{
public:
	virtual void Layout(cHTMLDrawContext *ctx);   // 0x909216
};
class cHtmlItem05 : public cHTMLElement
{
public:
	virtual void Layout(cHTMLDrawContext *ctx);   // 0x90931F
	virtual void Draw(cHTMLDrawContext *ctx);    // 0x9093CD
protected:
	int f1C;
	int f20;
	int f24;
	bool f28;
};

#pragma code_seg(".text$00909216")
void cHtmlItem16::Layout(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(1);
	cRZRect in(ctx->cursorX, ctx->cursorY, ctx->cursorX, ctx->cursorY);
	cRZRect out;
	ctx->ScreenRectToDocumentRect(&in, &out);
	area = out;
	flag9 = true;
}
#pragma code_seg(".text$0090931F")
void cHtmlItem05::Layout(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(1);
	if (f20 < 1)
		f20 = 1;
	if (f24 < 0)
		f24 = 0;
	if (f28 && f24 > 100)
		f24 = 100;
	int x = ctx->cursorX + 5;
	int y = ctx->cursorY + 5;
	int w;
	if (f28)
		w = (ctx->right - ctx->left - 10) * f24 / 100;
	else
		w = f24;
	cRZRect in(x, y, x + w, f20 + y);
	cRZRect out;
	ctx->ScreenRectToDocumentRect(&in, &out);
	area = out;
	flag9 = true;
	ctx->Op116(f20 + 10);
}
#pragma code_seg(".text$009093CD")
void cHtmlItem05::Draw(cHTMLDrawContext *ctx)
{
	static int h1 = ctx->dev->MakeColor(0xa0, 0xa0, 0xa0);
	static int h2 = ctx->dev->MakeColor(0x40, 0x40, 0x40);
	if (!flag9)
		Layout(ctx);
	if (ctx->gfx->BeginState(0x8004)) {
		cRZRect r;
		ctx->DocumentRectToScreenRect(&area, &r);
		ctx->gfx->DrawLine(r.left, r.top, r.right, r.top, h2, 1);
		if (f20 > 1) {
			ctx->gfx->DrawLine(r.left, r.top, r.left, r.bottom, h2, 1);
			ctx->gfx->DrawLine(r.left, r.bottom, r.right, r.bottom, h1, 1);
			ctx->gfx->DrawLine(r.right, r.top, r.right, r.bottom, h1, 1);
		}
		ctx->gfx->EndState(0x8004);
	}
}
#pragma code_seg()
