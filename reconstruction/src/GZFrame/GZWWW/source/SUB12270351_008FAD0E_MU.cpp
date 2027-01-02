// flags: o1
// cGZWinHTML::SetScrollPosition: clamps the scroll offset to the document size, moves the visible area and tells the two scroll bars.
#include "cGZWinHTML.h"
#include "cHTMLBODY.h"
#include "cHTMLDocument.h"
#include "cIGZWinScrollbar.h"
#include "cRZSize.h"

inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }
inline const int &Max(const int &a, const int &b) { return a > b ? a : b; }

#pragma code_seg(".text$008FAD0E")
void cGZWinHTML::SetScrollPosition(int x, int y)
{
	cRZSize documentSize;
	int oldX, oldY;
	GetDocumentSize(documentSize);
	GetScrollPosition(oldX, oldY);
	int width = layout.r1.Width();
	int height = layout.r1.Height();
	const cHTMLBODY *body = document->GetBody();
	int documentWidth = body->area.right;
	int documentHeight = body->area.bottom;
	x = Max(Min(documentWidth - width, x), 0);
	y = Max(Min(documentHeight - height, y), 0);
	if (oldX != x || oldY != y)
	{
		layout.r1.Set(x, y, x + width, y + height);
		if (horizontalBar)
			horizontalBar->SetValue(x);
		if (verticalBar)
			verticalBar->SetValue(y);
		InvalidateSelfAndParents();
	}
}
#pragma code_seg()
