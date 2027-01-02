#include "cGZWinBMP.h"
#include "cSC4SubBudgetWindow.h"
#include "cSLBuffer.h"

#pragma code_seg(".text$0077A390")
int32_t cSC4SubBudgetWindow::GetBudgetSegment(uint32_t imageID, uint32_t x, uint32_t y, cIGZWin *parent)
{
	cGZPersistResourceKey key(0x856ddbac, 0x46a006b0, imageID);
	cSLBuffer image(key, 1, false);
	cRZRect area = *image.mBuffer->GetBufferArea();
	cGZWinBMP *window = new cGZWinBMP();
	window->AddRef();
	window->SetArea(x, y, area.right + x, area.bottom + y);
	cIGZWinBMP *picture = window;
	picture->SetBMP(image.mBuffer);
	picture->SetWinBMPFlag(6, true);
	picture->AsIGZWin()->SetFlag(0x800, false);
	parent->ChildAdd(window);
	window->Release();
	return area.bottom;
}
#pragma code_seg()
