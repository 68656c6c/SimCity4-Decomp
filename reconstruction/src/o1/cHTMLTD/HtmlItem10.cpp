// flags: o1
// Methods of the item class with id 0x10 (vtable 0x00ACE264; constructor in
// w8_html3.cpp): a container laid out inside a drawing context.
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"

// graphics helper of the context (called through its vtable)
class cHtmlGfx
{
public:
	virtual void G00(); virtual void G01(); virtual void G02(); virtual void G03();
	virtual void G04(); virtual void G05();
	virtual bool BeginState(unsigned flags);
	virtual void EndState(unsigned flags);
	virtual void G08(); virtual void G09(); virtual void G10(); virtual void G11();
	virtual void G12(); virtual void G13(); virtual void G14(); virtual void G15();
	virtual void G16(); virtual void G17(); virtual void G18(); virtual void G19();
	virtual void DrawBox(unsigned handle, const cRZRect *rect, int flag);
};

struct cHTMLDrawContext
{
	void RenderLineElements(int x);                                  // 0x008FE1BB
	void DocumentRectToScreenRect(const cRZRect *in, cRZRect *out);      // 0x008FDEEC
	void ScreenRectToDocumentRect(const cRZRect *in, cRZRect *out);     // 0x008FDF8C
	void Op515(int v, int limit);                       // 0x008FE515
	void Op54E(int v, int limit);                       // 0x008FE54E

	int pad00[2];
	cHtmlGfx *gfx;     // +0x08
	int pad0C[10];
	int cursorX;       // +0x34
	int cursorY;       // +0x38
};

// a copy of a context for the duration of one item (0x68 bytes)
struct cHtmlSubCtx : public cHTMLDrawContext
{
	cHtmlSubCtx(cHTMLDrawContext *parent);   // 0x00909ECD
	~cHtmlSubCtx();                  // 0x008FB68A
	uint8_t rest[0x68 - sizeof(cHTMLDrawContext)];
};

class cHtmlItem10 : public cHTMLContainerElement
{
public:
	cHtmlItem10();
	virtual void Slot3(cHTMLDrawContext *ctx);
	virtual void Slot4();
	virtual void Slot5(cHTMLDrawContext *ctx);

	void Finish(cHTMLDrawContext *ctx);   // 0x00909089
protected:
	void *ptr28;
	int count2C;
	unsigned minWidth;     // +0x30
	unsigned handle;  // +0x34
	bool flag38;
	bool flag39;
};

#pragma code_seg(".text$00909F59")
void cHtmlItem10::Slot5(cHTMLDrawContext *ctx)
{
	cRZRect r;
	ctx->DocumentRectToScreenRect(&area, &r);
	if (flag38)
	{
		if (ctx->gfx->BeginState(0x8001))
		{
			ctx->gfx->DrawBox(handle, &r, 0);
			ctx->gfx->EndState(0x8001);
		}
	}
	cHtmlSubCtx sub(ctx);
	sub.Op515(r.left, 0x3FFFFFFF);
	sub.Op54E(r.right, 0x3FFFFFFF);
	DrawChildren(&sub);
	sub.RenderLineElements(1);
}

#pragma code_seg()
