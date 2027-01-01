// flags: o1
// cGZWinHTML: flags, gutters, images and URLs.
#include "cGZWinHTML.h"
#include "cHTMLBODY.h"
#include "cHTMLDocument.h"
#include "cIGZBuffer.h"
#include "cIGZWWWSystem.h"
#include "cIGZWinScrollbar.h"

#pragma code_seg(".text$008FA45D")
void cGZWinHTML::SetFlag(int32_t flag)
{
	int32_t f = htmlFlags;
	if (!(flag & f))
		SetFlags(f | flag);
}

#pragma code_seg(".text$008FA478")
void cGZWinHTML::ClearFlag(int32_t flag)
{
	int32_t f = htmlFlags;
	if (flag & f)
		SetFlags(~flag & f);
}

#pragma code_seg(".text$008FA495")
bool cGZWinHTML::IsFlagSet(int32_t flag)
{
	return (htmlFlags & flag) != 0;
}

#pragma code_seg(".text$008FA4A8")
void cGZWinHTML::SetFlags(int32_t flags)
{
	if (flags != htmlFlags)
		htmlFlags = flags;
}

#pragma code_seg(".text$008FA4BB")
void cGZWinHTML::GetGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom)
{
	left = gutterLeft;
	top = gutterTop;
	right = gutterRight;
	bottom = gutterBottom;
}

#pragma code_seg(".text$008FA65C")
void cGZWinHTML::GetScrollPosition(int32_t &x, int32_t &y)
{
	x = layout.r1.left;
	y = layout.r1.top;
}

#pragma code_seg(".text$008FA671")
bool cGZWinHTML::GetAnchorPosition(const cIGZString &anchor, cRZRect &area)
{
	cHTMLElement *element = document->FindAnchor(anchor);
	if (element && element->flag9)
	{
		area = element->area;
		return true;
	}
	return false;
}

#pragma code_seg(".text$008FA69F")
bool cGZWinHTML::GetScrollBarImageVertical(cIGZBuffer *&image, cRZRect &area) const
{
	image = verticalBarImage;
	area = verticalBarImageArea;
	return image != 0;
}

#pragma code_seg(".text$008FA6C9")
bool cGZWinHTML::GetScrollBarImageHorizontal(cIGZBuffer *&image, cRZRect &area) const
{
	image = horizontalBarImage;
	area = horizontalBarImageArea;
	return image != 0;
}

#pragma code_seg(".text$008FA5F3")
bool cGZWinHTML::SetWWWSystem(cIGZWWWSystem *system)
{
	if (webSystem != system)
	{
		if (system)
			system->AddRef();
		if (webSystem)
			webSystem->Release();
		webSystem = system;
	}
	return true;
}

#pragma code_seg(".text$008FA559")
void cGZWinHTML::RecalculateAll()
{
	if (document)
	{
		document->MarkPageLayoutStatus(false);
		InvalidateSelfAndParents();
	}
}
#pragma code_seg(".text$008FA57D")
bool cGZWinHTML::HitTestDocument(cHTMLElement **hit, int32_t x, int32_t y)
{
	if (document)
	{
		cHTMLBODY *body = document->GetBody();
		if (body && body->flag9 && IsPointInWindowWindowCoordinates(x, y))
		{
			int documentX = layout.r1.left - layout.r0.left + x;
			int documentY = layout.r1.top - layout.r0.top + y;
			return body->HitTest(hit, documentX, documentY) == 2;
		}
	}
	return false;
}

#pragma code_seg(".text$008FA6F3")
void cGZWinHTML::RemoveScrollBar(bool vertical, bool horizontal)
{
	bool changed = false;
	if (vertical && verticalBar)
	{
		changed = true;
		ChildDelete(verticalBar->AsIGZWin());
		verticalBar->Release();
		verticalBar = 0;
	}
	if (horizontal && horizontalBar)
	{
		changed = true;
		ChildDelete(horizontalBar->AsIGZWin());
		horizontalBar->Release();
		horizontalBar = 0;
	}
	if (changed)
		RecalculateAll();
}
#pragma code_seg(".text$008FC327")
bool cGZWinHTML::GetURL(cRZString &url)
{
	url = currentURL.GetFullURL();
	return !url.empty();
}

#pragma code_seg(".text$008FC350")
bool cGZWinHTML::GetNewURL(cRZString &url)
{
	url = newURL.GetFullURL();
	return !url.empty();
}
#pragma code_seg(".text$008FB733")
uint32_t cGZWinHTML::GetLoadStatus()
{
	return documentState;
}

#pragma code_seg(".text$008FB73A")
void cGZWinHTML::SetMissingBitmapPath(const cIGZString &path)
{
	missingBitmapPath = path;
}
#pragma code_seg()
