// flags: o1
// Layout-item methods of the HTML view (inferred names; offsets exact).
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cIGZFont.h"

#define FLD(T, off) (*(T *)((char *)this + (off)))

// a cell on the current line (name inferred)
class cHtmlCell
{
public:
	virtual int Align();                                   // slot 0
	virtual void GetSize(int *w, int *h);                  // slot 1
	virtual bool Fit(int avail, int *used, int force);     // slot 2
	virtual bool Place(void *ctx);                         // slot 3
	virtual bool IsDone();                                 // slot 4
};

struct cRect2
{
	int l, t, r, b;
	unsigned Width() const { return r - l; }
};

class cHtmlLayout
{
public:
	void Layout(cHTMLDrawContext *ctx);         // 0x009094DF
	void ExpandDrawRect(cHTMLDrawContext *ctx);   // 0x00909089
};

#pragma code_seg(".text$00909089")
void cHtmlLayout::ExpandDrawRect(cHTMLDrawContext *c)
{
	if (!FLD(int, 0x2c))
	{
		if (!FLD(bool, 8))
		{
			cRect2 tmp;
			int x = c->f34;
			int y = c->cursorY;
			tmp.l = x;
			tmp.r = x + 1;
			tmp.t = y;
			tmp.b = y + 1;
			c->ScreenRectToDocumentRect((cRZRect *)&tmp, &FLD(cRZRect, 0xc));
			FLD(bool, 8) = true;
		}
		if (FLD(cRect2, 0xc).Width() < FLD(unsigned, 0x30))
			FLD(int, 0x14) = FLD(int, 0xc) + FLD(unsigned, 0x30);
	}
}

#pragma code_seg(".text$009094DF")
void cHtmlLayout::Layout(cHTMLDrawContext *ctx)
{
	if (FLD(int, 0x2c) && FLD(int, 0x30))
	{
		int mode = FLD(int, 0x34);
		if (mode == 0)
		{
			ctx->RenderLineElements(true);
			int left = ctx->f40;
			cRZRect rc(left, ctx->cursorY, FLD(int, 0x2c) + left, FLD(int, 0x30) + ctx->cursorY);
			cRZRect out;
			ctx->ScreenRectToDocumentRect(&rc, &out);
			FLD(cRZRect, 0xc) = out;
			FLD(bool, 9) = true;
			ctx->f34 = rc.right;
			ctx->Op515(rc.right, rc.bottom);
		}
		else if (mode == 1)
		{
			ctx->RenderLineElements(true);
			int a = ctx->f48 - FLD(int, 0x2c);
			int left = std::max(a, ctx->f40);
			cRZRect rc(left, ctx->cursorY, FLD(int, 0x2c) + left, FLD(int, 0x30) + ctx->cursorY);
			cRZRect out;
			ctx->ScreenRectToDocumentRect(&rc, &out);
			FLD(cRZRect, 0xc) = out;
			FLD(bool, 9) = true;
			ctx->Op54E(rc.left, rc.bottom);
		}
		else
			ctx->F8FE492((cHtmlCell *)&FLD(char, 0x1c));
	}
	else
		FLD(bool, 9) = true;
}

#pragma code_seg()
