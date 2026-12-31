// flags: o1
// cHTMLContainerElement (name inferred): an HTML layout item that owns a list of
// child items (vtable 0x00ACD5E8). It forwards the item protocol to its
// children and keeps the union of their areas.
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"

void __stdcall UnionRect(cRZRect *dst, const cRZRect *src);   // 0x005DC980

#pragma code_seg(".text$00908459")
void cHTMLContainerElement::Slot10(int arg)
{
	std::vector<cHTMLElement *>::iterator it = children.begin();
	std::vector<cHTMLElement *>::iterator end = children.end();
	for (; it != end; ++it)
		(*it)->Slot10(arg);
}

#pragma code_seg(".text$0090888C")
void cHTMLContainerElement::Slot1(cHTMLElement *child)
{
	children.push_back(child);
}

#pragma code_seg(".text$009086B7")
cHTMLContainerElement::~cHTMLContainerElement()
{
	std::vector<cHTMLElement *>::iterator it = children.begin();
	std::vector<cHTMLElement *>::iterator end = children.end();
	for (; it != end; ++it)
		delete *it;
	children.clear();
}

#pragma code_seg(".text$00908F93")
bool cHTMLElement::Visible(cHTMLDrawContext *ctx)
{
	return ctx->Test(&area, 0);
}

#pragma code_seg(".text$00909879")
void cHTMLContainerElement::Slot5(cHTMLDrawContext *ctx)
{
	DrawChildren(ctx);
}

#pragma code_seg(".text$00909A07")
void cHTMLContainerElement::Slot3(cHTMLDrawContext *ctx)
{
	ResetChildren(ctx);
}

#pragma code_seg(".text$00909A0C")
void cHTMLContainerElement::Slot4()
{
	PostLayoutContainer();
}

#pragma code_seg(".text$00909263")
void cHTMLContainerElement::DrawChildren(cHTMLDrawContext *ctx)
{
	std::vector<cHTMLElement *>::iterator it = children.begin();
	std::vector<cHTMLElement *>::iterator end = children.end();
	for (; it != end; ++it)
	{
		cHTMLElement *child = *it;
		if (child->Visible(ctx))
			child->Slot5(ctx);
	}
}

#pragma code_seg(".text$00909299")
void cHTMLContainerElement::ResetChildren(cHTMLDrawContext *ctx)
{
	flag8 = false;
	std::vector<cHTMLElement *>::iterator it = children.begin();
	std::vector<cHTMLElement *>::iterator end = children.end();
	for (; it != end; ++it)
		(*it)->Slot3(ctx);
}

#pragma code_seg(".text$009092BE")
void cHTMLContainerElement::PostLayoutContainer()
{
	std::vector<cHTMLElement *>::iterator it = children.begin();
	std::vector<cHTMLElement *>::iterator end = children.end();
	for (; it != end; ++it)
	{
		cHTMLElement *child = *it;
		child->Slot4();
		if (child->flag9)
			AddDrawRect(&child->area);
	}
	flag9 = true;
}

#pragma code_seg(".text$00908F85")
void cHTMLContainerElement::DrawIfSet(cHTMLDrawContext *ctx)
{
	if (!flag9)
		Slot3(ctx);
}

#pragma code_seg(".text$009092F8")
void cHTMLContainerElement::LayoutPlain(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(1);
	ResetChildren(ctx);
	ctx->RenderLineElements(1);
}

#pragma code_seg(".text$009096A4")
void cHTMLContainerElement::LayoutLine(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(1);
	ctx->Op579(ctx->f40 + 0x14);
	ctx->f34 = ctx->f40;
	ResetChildren(ctx);
	ctx->RenderLineElements(1);
	ctx->Op183();
}

#pragma code_seg(".text$009096E6")
void cHTMLContainerElement::LayoutIndent(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(1);
	ctx->Op579(ctx->f40);
	ResetChildren(ctx);
	ctx->RenderLineElements(1);
	ctx->Op183();
}

#pragma code_seg(".text$0090971E")
void cHTMLContainerElement::LayoutBlock(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(1);
	ctx->Op116(6);
	ResetChildren(ctx);
	ctx->RenderLineElements(1);
	ctx->Op116(6);
}

#pragma code_seg(".text$0090996D")
void cHTMLContainerElement::LayoutHeading(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(1);
	ctx->Op116(0xC);
	ctx->Op579(ctx->f40 + 0x14);
	ctx->f34 = ctx->f40;
	ResetChildren(ctx);
	ctx->RenderLineElements(1);
	ctx->Op183();
	ctx->Op116(0xC);
}

#pragma code_seg(".text$009099C1")
void cHTMLContainerElement::DrawEnsured(cHTMLDrawContext *ctx)
{
	if (!flag9)
		Slot3(ctx);
	DrawChildren(ctx);
}

#pragma code_seg(".text$009099E2")
void cHTMLContainerElement::LayoutStyled(cHTMLDrawContext *ctx)
{
	ctx->InitForFreshPainting();
	ResetChildren(ctx);
	ctx->RenderLineElements(1);
}

#pragma code_seg()
