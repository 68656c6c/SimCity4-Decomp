#include "cGZWinBMP.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLBuffer.h"

#pragma code_seg(".text$0077A250")
void cSC4SubBudgetWindow::add_Bitmap(uint32_t imageID, uint32_t x, uint32_t y, cIGZWin *parent, uint32_t id)
{
	cSLBuffer image(0x856ddbac, 0x46a006b0, imageID, 1, false);
	cRZRect area = *image.mBuffer->GetBufferArea();
	cGZWinBMP *window = new cGZWinBMP();
	window->AddRef();
	window->SetArea(x, y, area.right + x, area.bottom + y);
	cIGZWinBMP *picture = window;
	picture->SetBMP(image.mBuffer);
	picture->SetWinBMPFlag(4, true);
	picture->AsIGZWin()->SetFlag(0x20000, true);
	picture->AsIGZWin()->SetFlag(0x10000, true);
	picture->AsIGZWin()->SetFlag(0x800, false);
	picture->AsIGZWin()->SetFlag(4, true);
	picture->AsIGZWin()->SetID(id);
	parent->ChildAdd(window);
	window->Release();
}
#pragma code_seg()
