// flags: o1
// cGZWinHTML: input, scroll bars, areas and scrolling to an anchor.
#include "cGZWinHTML.h"
#include "cHTMLAnchor.h"
#include "cHTMLBODY.h"
#include "cRZSize.h"
#include "cHTMLDocument.h"
#include "cIGZCursor.h"
#include "cIGZFramework.h"
#include "cIGZWWWSystem.h"
#include "cIGZWinScrollbar.h"
#include "models/RZSysServPtr.h"

cIGZFramework *RZGetFramework();   // 0x008793EC
void CopyTextSizes(const uint32_t *first, const uint32_t *last, uint32_t *out);   // 0x008FB654, the library's copy


#pragma code_seg(".text$008FA40C")
bool cGZWinHTML::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 1:
		*outPtr = static_cast<cIGZWinHTML *>(this);
		break;
	case 0x22ba0121:
		*outPtr = static_cast<cIGZWin *>(this);
		break;
	case 0x452294aa:
		*outPtr = static_cast<cIGZMessageTarget2 *>(this);
		break;
	case 0x4a11fd4a:
		*outPtr = static_cast<cIGZWinHTML *>(this);
		break;
	default:
		return cGZWin::QueryInterface(iid, outPtr);
	}
	AddRef();
	return true;
}

#pragma code_seg(".text$008FA62A")
void cGZWinHTML::SetFillColor(uint8_t red, uint8_t green, uint8_t blue)
{
	cGZWin::SetFillColor(red, green, blue);
	layout.f3c = MakeFillColor(red, green, blue);
}

#pragma code_seg(".text$008FA776")
void cGZWinHTML::SetScrollBarValues(bool rangeToo)
{
	if (document && document->GetBody())
	{
		cHTMLBODY *body = document->GetBody();
		if (verticalBar)
		{
			if (rangeToo)
			{
				int range = body->area.bottom;
				int line = range / 0x14;
				int visible = layout.r1.Height();
				int last = range - visible;
				if (last < 0)
					last = 0;
				verticalBar->SetMinMax(0, last);
				verticalBar->SetLineAndPageCount(line, range / visible + 1);
			}
			verticalBar->SetValue(layout.r1.top);
		}
		// the original sets the vertical bar here too
		if (horizontalBar)
		{
			if (rangeToo)
			{
				int range = body->area.right;
				int visible = layout.r1.Width();
				int line = range / 0xf;
				int last = range - visible;
				if (last < 0)
					last = 0;
				verticalBar->SetMinMax(0, last);
				verticalBar->SetLineAndPageCount(line, range / visible + 1);
			}
			verticalBar->SetValue(layout.r1.left);
		}
	}
}

#pragma code_seg(".text$008FA88A")
void cGZWinHTML::SetScrollBarSizes()
{
	if (verticalBar)
	{
		cIGZWin *sized = verticalBar->AsIGZWin();
		cIGZWin *bar = verticalBar->AsIGZWin();
		bar->SetArea(1 - sized->GetW() + GetW(), 0, GetW(), GetH());
	}
	if (horizontalBar)
	{
		cIGZWin *sized = horizontalBar->AsIGZWin();
		cIGZWin *bar = horizontalBar->AsIGZWin();
		bar->SetArea(0, GetH() - sized->GetH(), GetW(), GetH());
	}
}

#pragma code_seg(".text$008FA948")
template <>
cRZSysServPtrGame<cIGZWWWSystem, 0x449b1912, 0x449b1939>::cRZSysServPtrGame()
{
	srv = 0;
	cIGZFramework *framework = RZGetFramework();
	if (framework)
		framework->GetSystemService(0x449b1939, 0x449b1912, reinterpret_cast<void **>(&srv));
}

#pragma code_seg(".text$008FAAA8")
bool cGZWinHTML::GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags)
{
	cHTMLElement *hit;
	cRZAutoRefCount<cGZWinHTML> hold(this);
	cRZCriticalSectionHolder lock(documentLock);
	if (HitTestDocument(&hit, x, y))
		hit->Slot8(&layout);
	return true;
}

#pragma code_seg(".text$008FAB08")
bool cGZWinHTML::GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags)
{
	cHTMLElement *hit;
	cRZAutoRefCount<cGZWinHTML> hold(this);
	cRZCriticalSectionHolder lock(documentLock);
	if (HitTestDocument(&hit, x, y))
	{
		hit->Slot9(&layout);
		if (hit->id == 4)
		{
			cHTMLAnchor *anchor = static_cast<cHTMLAnchor *>(hit);
			cRZString *url = anchor->fullURL;
			if (!url)
				url = anchor->href;
			if (url)
				DoLinkJump(*url);
		}
	}
	return true;
}

#pragma code_seg(".text$008FAB8B")
bool cGZWinHTML::GZOnMouseMove(int32_t x, int32_t y, uint32_t flags)
{
	cHTMLElement *hit;
	cRZCriticalSectionHolder lock(documentLock);
	if (htmlFlags & kFollowLinks)
	{
		if (HitTestDocument(&hit, x, y) && hit->id == 4 && (static_cast<cHTMLAnchor *>(hit)->href || static_cast<cHTMLAnchor *>(hit)->fullURL))
			SetCursor(linkCursor, true);
		else
			SetCursor(normalCursor, true);
	}
	return true;
}

#pragma code_seg(".text$008FAC82")
void cGZWinHTML::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cRZPoint oldSize;
	oldSize.x = area.right - area.left;
	oldSize.y = area.bottom - area.top;
	cGZWin::SetArea(left, top, right, bottom);
	SetHTMLPaintArea();
	cRZPoint newSize;
	newSize.x = area.right - area.left;
	newSize.y = area.bottom - area.top;
	if (!(oldSize == newSize))
		RecalculateAll();
	else if (parent)
		parent->InvalidateSelfAndParents();
}

#pragma code_seg(".text$008FB127")
void cGZWinHTML::SetGutters(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	gutterLeft = left;
	gutterTop = top;
	gutterRight = right;
	gutterBottom = bottom;
	SetHTMLPaintArea();
	RecalculateAll();
}

#pragma code_seg(".text$008FADE4")
bool cGZWinHTML::ScrollToAnchor(const cIGZString &anchor)
{
	cHTMLElement *element = document->FindAnchor(anchor);
	if (element && element->flag9)
	{
		int32_t height = area.bottom - gutterBottom - gutterTop - area.top;
		int32_t width = area.right - gutterRight - gutterLeft - area.left;
		int32_t x, y;
		GetScrollPosition(x, y);
		if (element->area.right > x + width)
			x += element->area.left - element->area.right + width;
		if (element->area.left < x)
			x = element->area.left;
		if (element->area.bottom > y + height)
			y += element->area.top - element->area.bottom + height;
		if (element->area.top < y)
			y = element->area.top;
		SetScrollPosition(x, y);
		return true;
	}
	return false;
}

#pragma code_seg(".text$008FB31A")
bool cGZWinHTML::TestForPossibleScrollBarAdditionOrRemoval()
{
	if (document && document->GetBody())
	{
		bool addVertical = false, addHorizontal = false, removeVertical = false, removeHorizontal = false;
		cHTMLBODY *body = document->GetBody();
		uint32_t f = htmlFlags;
		if (f & kVerticalScrollBar)
		{
			if (body->area.bottom > layout.r1.Height())
			{
				if (!verticalBar)
					addVertical = true;
			}
			else if (verticalBar)
				removeVertical = true;
		}
		if (f & kHorizontalScrollBar)
		{
			if (body->area.right > layout.r1.Width())
			{
				if (!horizontalBar)
					addHorizontal = true;
			}
			else if (horizontalBar)
				removeHorizontal = true;
		}
		if (removeVertical || removeHorizontal)
			RemoveScrollBar(removeVertical, removeHorizontal);
		if (addVertical || addHorizontal)
			AddScrollBar(addVertical, addHorizontal);
	}
	return true;
}

#pragma code_seg(".text$008FB5E5")
void cGZWinHTML::GetDocumentSize(cRZSize &size)
{
	cHTMLBODY *body = document->GetBody();
	if (body)
	{
		if (!document->IsLaidOut())
		{
			cHTMLDrawContext *context = &layout;
			context->InitForFreshPainting();
			body->Layout(context);
			body->Slot4();
			document->MarkPageLayoutStatus(true);
			TestForPossibleScrollBarAdditionOrRemoval();
		}
		size.width = body->area.right;
		size.height = body->area.bottom;
	}
	else
	{
		size.height = 0;
		size.width = 0;
	}
}

#pragma code_seg(".text$008FB66F")
void cGZWinHTML::SetTextSizeTable(const uint32_t *sizes)
{
	CopyTextSizes(sizes, sizes + 7, textSizes);
}

#pragma code_seg(".text$008FAC01")
bool cGZWinHTML::SetHTMLPaintArea()
{
	cRZRect old = layout.r0;
	layout.r0 = rect24;
	cRZRect *paintArea = &layout.r0;
	paintArea->left += gutterLeft;
	layout.r0.right -= gutterRight;
	layout.r0.top += gutterTop;
	layout.r0.bottom -= gutterBottom;
	layout.r1.right = layout.r1.left + paintArea->right - paintArea->left;
	layout.r1.bottom = layout.r1.top - paintArea->top + paintArea->bottom;
	return !(old == *paintArea);
}
#pragma code_seg()
