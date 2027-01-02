// flags: o1
// cGZWinHTML: the scroll bars and their images.
#include "cGZWinHTML.h"
#include "cIGZBuffer.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinScrollbar.h"

#pragma code_seg(".text$008FAEA0")
bool cGZWinHTML::SetScrollBarImageVertical(cIGZBuffer *image, const cRZRect &area)
{
	if (image)
		image->AddRef();
	cIGZBuffer **held = &verticalBarImage;
	if (*held)
		(*held)->Release();
	*held = image;
	verticalBarImageArea = area;
	if (image && verticalBar)
	{
		if (verticalBarImageArea.IsEmpty())
			verticalBar->ImageSetup(*image->GetBufferArea(), image, 0);
		else
			verticalBar->ImageSetup(verticalBarImageArea, image, 0);
	}
	return true;
}

#pragma code_seg(".text$008FAF21")
bool cGZWinHTML::SetScrollBarImageHorizontal(cIGZBuffer *image, const cRZRect &area)
{
	if (image)
		image->AddRef();
	cIGZBuffer **held = &horizontalBarImage;
	if (*held)
		(*held)->Release();
	*held = image;
	horizontalBarImageArea = area;
	if (image && horizontalBar)
	{
		if (horizontalBarImageArea.IsEmpty())
			horizontalBar->ImageSetup(*image->GetBufferArea(), image, 0);
		else
			horizontalBar->ImageSetup(horizontalBarImageArea, image, 0);
	}
	return true;
}

#pragma code_seg(".text$008FAFA2")
bool cGZWinHTML::AddScrollBar(bool vertical, bool horizontal)
{
	bool changed = false;
	if (vertical && (htmlFlags & kVerticalScrollBar) && !verticalBar)
	{
		changed = true;
		cIGZWinScrollbar *bar = RZGetWinCtrlMgr()->CreateScrollbar(0, 2, 0, 0x64, 0);
		verticalBar = bar;
		if (bar)
		{
			cIGZBuffer *image = verticalBarImage;
			if (image)
			{
				if (verticalBarImageArea.IsEmpty())
					verticalBar->ImageSetup(*image->GetBufferArea(), image, 0);
				else
					verticalBar->ImageSetup(verticalBarImageArea, image, 0);
			}
			ChildAdd(verticalBar->AsIGZWin());
		}
		else
			ClearFlag(kVerticalScrollBar);
	}
	if (horizontal && (htmlFlags & kHorizontalScrollBar) && !horizontalBar)
	{
		changed = true;
		cIGZWinScrollbar *bar = RZGetWinCtrlMgr()->CreateScrollbar(1, 1, 0, 0x64, 0);
		horizontalBar = bar;
		if (bar)
		{
			cIGZBuffer *image = horizontalBarImage;
			if (image)
			{
				if (horizontalBarImageArea.IsEmpty())
					horizontalBar->ImageSetup(*image->GetBufferArea(), image, 0);
				else
					horizontalBar->ImageSetup(horizontalBarImageArea, image, 0);
			}
			ChildAdd(horizontalBar->AsIGZWin());
		}
		else
			ClearFlag(kHorizontalScrollBar);
	}
	if (changed)
	{
		RecalculateAll();
		SetScrollBarSizes();
		SetScrollBarValues(true);
	}
	return true;
}
#pragma code_seg()
