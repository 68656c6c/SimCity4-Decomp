// flags: o1
// cGZWinHTML::GZPaint: background, border and document.
#include "cGZWinHTML.h"
#include "cHTMLBODY.h"
#include "cHTMLDocument.h"
#include "cIGZBuffer.h"

bool RZDrawBltTiled(cIGZBuffer *target, cIGZBuffer *image, const cRZRect &imageArea, const cRZRect &area, int offsetX, int offsetY, const cRZRect *clip);   // 0x008D8BC0
bool DrawRectangleOutline(cIGZBuffer *target, const cRZRect &area, uint32_t color, uint32_t width);   // 0x00931180

#pragma code_seg(".text$008FB3F5")
inline void SetBuffer(cIGZBuffer *newBuffer, cIGZBuffer *&buffer) { if (buffer != newBuffer) buffer = newBuffer; }
bool cGZWinHTML::GZPaint()
{
	SetBuffer(member68, layout.buffer);
	if (documentState != kLoaded) return true;
	cHTMLBODY *body = 0;
	cHTMLDocument *current = document;
	if (current) body = current->GetBody();
	if (!body) {
		if (htmlFlags & kFillBackground) {
			if (member68->Lock(0x8001)) {
				member68->Fill(GetFillColor(), rect24, 0);
				member68->Unlock(0x8001);
			}
		}
		return true;
	}
	if (SetHTMLPaintArea()) document->MarkPageLayoutStatus(false);
	if (body->backgroundColor) cGZWin::SetFillColor(*body->backgroundColor);
	if (body->backgroundImage) {
		if (member68->Lock(0x8010)) {
			if (body->fixedBackground) {
				RZDrawBltTiled(member68, body->backgroundImage, *body->backgroundImage->GetBufferArea(), rect24, 0, 0, 0);
			} else {
				int height = body->backgroundImage->Height();
				int offset = height - layout.r1.top % height;
				RZDrawBltTiled(member68, body->backgroundImage, *body->backgroundImage->GetBufferArea(), rect24, 0, offset, 0);
			}
			member68->Unlock(0x8010);
		}
	} else if (htmlFlags & kFillBackground) {
		if (member68->Lock(0x8001)) {
			member68->Fill(GetFillColor(), rect24, 0);
			member68->Unlock(0x8001);
		}
	}
	if (htmlFlags & kBorder) {
		if (member68->Lock(0x8008)) {
			DrawRectangleOutline(member68, rect24, borderColor, 1);
			member68->Unlock(0x8008);
		}
	}
	if (!document->IsLaidOut()) {
		cHTMLDrawContext *context = &layout;
		context->InitForFreshPainting();
		body->Layout(context);
		body->Slot4();
		document->MarkPageLayoutStatus(true);
		TestForPossibleScrollBarAdditionOrRemoval();
	}
	layout.InitForFreshPainting();
	body->Draw(&layout);
	return true;
}
#pragma code_seg()
