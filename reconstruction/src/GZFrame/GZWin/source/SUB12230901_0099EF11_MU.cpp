// flags: o1
// cGZWinFileBrowser::CreateDefaultIcon (0x0099EF11): paints one of the seven
// built-in 16x16 file browser icons (folders, files, drives) into a buffer
// with lines, filled rectangles and ellipses in a small palette, on a
// magenta colour-keyed background.
#include "gzcom.h"
#include "cGZWinFileBrowser.h"
#include "cIGZBuffer.h"

bool RZDrawDrawCircle(cIGZBuffer *buffer, int32_t left, int32_t top, int32_t right, int32_t bottom, uint32_t color, uint32_t width);   // 0x008D6CF0
void FillEllipse(cIGZBuffer *buffer, int32_t left, int32_t top, int32_t right, int32_t bottom, uint32_t color);   // 0x00932670

#pragma code_seg(".text$0099EF11")
bool cGZWinFileBrowser::CreateDefaultIcon(uint32_t icon, cIGZBuffer *buffer, cRZRect *rect)
{
	if (buffer)
	{
		uint32_t magenta = MakeFillColor(0xFF, 0, 0xFF);
		uint32_t black = MakeFillColor(0, 0, 0);
		uint32_t cream = MakeFillColor(0xFF, 0xF8, 0x90);
		uint32_t lightGray = MakeFillColor(0xBF, 0xB8, 0xBF);
		uint32_t darkGray = MakeFillColor(0x7F, 0x78, 0x7F);
		uint32_t gray = MakeFillColor(0x70, 0x70, 0x70);
		uint32_t midGray = MakeFillColor(0xAF, 0xB0, 0xAF);
		uint32_t white = MakeFillColor(0xFF, 0xFF, 0xFF);
		if (buffer->Lock(0x8001))
		{
			buffer->Fill(magenta, rect);
			buffer->Unlock(0x8001);
		}
		buffer->SetTransparency(magenta);
		switch (icon)
		{
			case 6:
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(2, 15, 14, 15, black, 1);
					buffer->DrawLine(15, 14, 15, 14, black, 1);
					buffer->DrawLine(16, 13, 16, 10, black, 1);
					buffer->DrawLine(2, 9, 15, 9, gray, 1);
					buffer->DrawLine(15, 10, 15, 13, gray, 1);
					buffer->DrawLine(2, 14, 14, 14, gray, 1);
					buffer->DrawLine(1, 10, 1, 14, gray, 1);
					buffer->DrawLine(3, 12, 12, 12, gray, 1);
					buffer->DrawLine(3, 10, 13, 10, white, 1);
					buffer->DrawLine(2, 10, 2, 13, white, 1);
					buffer->DrawLine(5, 13, 12, 13, white, 1);
					buffer->DrawLine(14, 10, 14, 13, MakeFillColor(144, 144, 144), 1);
					buffer->DrawLine(3, 11, 12, 11, MakeFillColor(175, 175, 175), 1);
					buffer->DrawLine(13, 11, 13, 13, MakeFillColor(175, 175, 175), 1);
					buffer->DrawLine(3, 13, 3, 13, MakeFillColor(0, 248, 0), 1);
					buffer->DrawLine(4, 13, 4, 13, MakeFillColor(0, 120, 0), 1);
					buffer->DrawLine(9, 2, 9, 8, gray, 1);
					buffer->DrawLine(10, 1, 15, 1, gray, 1);
					buffer->DrawLine(16, 2, 16, 8, black, 1);
					buffer->DrawLine(10, 9, 15, 9, black, 1);
					buffer->DrawLine(10, 6, 15, 6, midGray, 1);
					buffer->DrawLine(10, 7, 10, 8, midGray, 1);
					buffer->DrawLine(15, 7, 15, 8, midGray, 1);
					buffer->DrawLine(11, 7, 14, 7, darkGray, 1);
					buffer->DrawLine(11, 7, 14, 7, darkGray, 1);
					buffer->DrawLine(11, 8, 11, 8, darkGray, 1);
					buffer->DrawLine(14, 8, 14, 8, darkGray, 1);
					buffer->DrawLine(12, 8, 12, 8, black, 1);
					buffer->DrawLine(15, 4, 15, 4, black, 1);
					buffer->Unlock(0x8004);
				}
				break;
			case 5:
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(2, 15, 14, 15, black, 1);
					buffer->DrawLine(15, 14, 15, 14, black, 1);
					buffer->DrawLine(16, 13, 16, 10, black, 1);
					buffer->DrawLine(2, 9, 15, 9, gray, 1);
					buffer->DrawLine(15, 10, 15, 13, gray, 1);
					buffer->DrawLine(2, 14, 14, 14, gray, 1);
					buffer->DrawLine(1, 10, 1, 14, gray, 1);
					buffer->DrawLine(3, 12, 12, 12, gray, 1);
					buffer->DrawLine(3, 10, 13, 10, white, 1);
					buffer->DrawLine(2, 10, 2, 13, white, 1);
					buffer->DrawLine(5, 13, 12, 13, white, 1);
					buffer->DrawLine(14, 10, 14, 13, MakeFillColor(144, 144, 144), 1);
					buffer->DrawLine(3, 11, 12, 11, MakeFillColor(175, 175, 175), 1);
					buffer->DrawLine(13, 11, 13, 13, MakeFillColor(175, 175, 175), 1);
					buffer->DrawLine(3, 13, 3, 13, MakeFillColor(0, 248, 0), 1);
					buffer->DrawLine(4, 13, 4, 13, MakeFillColor(0, 120, 0), 1);
					buffer->Unlock(0x8004);
				}
				if (buffer->Lock(0x8200))
				{
					RZDrawDrawCircle(buffer, 4, 1, 16, 13, black, 1);
					buffer->Unlock(0x8200);
				}
				if (buffer->Lock(0x8100))
				{
					FillEllipse(buffer, 5, 2, 15, 12, MakeFillColor(191, 191, 191));
					buffer->Unlock(0x8100);
				}
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(10, 7, 10, 7, magenta, 1);
					buffer->DrawLine(9, 7, 9, 7, black, 1);
					buffer->DrawLine(10, 6, 10, 6, black, 1);
					buffer->DrawLine(11, 7, 11, 7, black, 1);
					buffer->DrawLine(10, 8, 10, 8, black, 1);
					buffer->Unlock(0x8004);
				}
				break;
			case 4:
				if (buffer->Lock(0x8001))
				{
					buffer->Fill(midGray, 3, 3, 15, 9, 0);
					buffer->Unlock(0x8001);
				}
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(2, 10, 14, 10, black, 1);
					buffer->DrawLine(15, 9, 15, 9, black, 1);
					buffer->DrawLine(16, 9, 16, 3, black, 1);
					buffer->DrawLine(3, 2, 15, 2, gray, 1);
					buffer->DrawLine(15, 3, 15, 8, gray, 1);
					buffer->DrawLine(2, 9, 14, 9, gray, 1);
					buffer->DrawLine(1, 4, 1, 9, gray, 1);
					buffer->DrawLine(2, 3, 2, 3, gray, 1);
					buffer->DrawLine(3, 7, 12, 7, gray, 1);
					buffer->DrawLine(2, 4, 13, 4, white, 1);
					buffer->DrawLine(3, 8, 12, 8, white, 1);
					buffer->DrawLine(14, 4, 14, 8, MakeFillColor(144, 144, 144), 1);
					buffer->DrawLine(2, 5, 2, 8, MakeFillColor(208, 208, 208), 1);
					buffer->DrawLine(11, 5, 11, 5, MakeFillColor(0, 200, 0), 1);
					buffer->DrawLine(12, 5, 12, 5, MakeFillColor(0, 120, 0), 1);
					buffer->DrawLine(8, 10, 9, 10, black, 1);
					buffer->DrawLine(9, 11, 9, 11, black, 1);
					buffer->DrawLine(1, 13, 6, 13, black, 1);
					buffer->DrawLine(11, 13, 16, 13, black, 1);
					buffer->DrawLine(7, 14, 9, 14, black, 1);
					buffer->DrawLine(10, 12, 10, 14, black, 1);
					buffer->DrawLine(8, 11, 8, 11, lightGray, 1);
					buffer->DrawLine(1, 12, 6, 12, lightGray, 1);
					buffer->DrawLine(11, 12, 16, 12, lightGray, 1);
					buffer->DrawLine(7, 12, 8, 12, MakeFillColor(0, 120, 0), 1);
					buffer->DrawLine(9, 12, 9, 13, MakeFillColor(0, 120, 0), 1);
					buffer->DrawLine(7, 13, 7, 13, MakeFillColor(255, 255, 0), 1);
					buffer->Unlock(0x8004);
				}
				break;
			case 3:
				if (buffer->Lock(0x8001))
				{
					buffer->Fill(midGray, 3, 5, 15, 11, 0);
					buffer->Unlock(0x8001);
				}
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(2, 12, 14, 12, black, 1);
					buffer->DrawLine(15, 11, 15, 11, black, 1);
					buffer->DrawLine(16, 10, 16, 5, black, 1);
					buffer->DrawLine(3, 4, 15, 4, gray, 1);
					buffer->DrawLine(15, 5, 15, 10, gray, 1);
					buffer->DrawLine(2, 11, 14, 11, gray, 1);
					buffer->DrawLine(1, 6, 1, 11, gray, 1);
					buffer->DrawLine(2, 5, 2, 5, gray, 1);
					buffer->DrawLine(3, 9, 12, 9, gray, 1);
					buffer->DrawLine(2, 6, 13, 6, white, 1);
					buffer->DrawLine(3, 10, 12, 10, white, 1);
					buffer->DrawLine(14, 6, 14, 10, MakeFillColor(144, 144, 144), 1);
					buffer->DrawLine(2, 7, 2, 10, MakeFillColor(208, 208, 208), 1);
					buffer->DrawLine(11, 7, 11, 7, MakeFillColor(0, 200, 0), 1);
					buffer->DrawLine(12, 7, 12, 7, MakeFillColor(0, 120, 0), 1);
					buffer->Unlock(0x8004);
				}
				break;
			case 2:
				if (buffer->Lock(0x8001))
				{
					buffer->Fill(white, 4, 2, 14, 15, 0);
					buffer->Unlock(0x8001);
				}
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(3, 16, 15, 16, black, 1);
					buffer->DrawLine(15, 15, 15, 4, black, 1);
					buffer->DrawLine(12, 4, 14, 4, black, 1);
					buffer->DrawLine(4, 15, 14, 15, lightGray, 1);
					buffer->DrawLine(14, 14, 14, 5, lightGray, 1);
					buffer->DrawLine(12, 2, 12, 3, lightGray, 1);
					buffer->DrawLine(3, 2, 3, 15, darkGray, 1);
					buffer->DrawLine(3, 1, 11, 1, darkGray, 1);
					buffer->DrawLine(12, 1, 14, 3, darkGray, 1);
					buffer->Unlock(0x8004);
				}
				break;
			case 1:
				if (buffer->Lock(0x8001))
				{
					buffer->Fill(cream, 1, 4, 16, 15, 0);
					buffer->Unlock(0x8001);
				}
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(1, 4, 15, 4, black, 1);
					buffer->DrawLine(1, 5, 1, 14, black, 1);
					buffer->DrawLine(2, 14, 15, 14, black, 1);
					buffer->DrawLine(15, 5, 15, 13, black, 1);
					buffer->DrawLine(3, 3, 8, 3, cream, 1);
					buffer->DrawLine(3, 2, 8, 2, black, 1);
					buffer->DrawLine(2, 3, 2, 4, black, 1);
					buffer->DrawLine(9, 3, 9, 4, black, 1);
					buffer->Unlock(0x8004);
				}
				break;
			case 0:
				if (buffer->Lock(0x8001))
				{
					buffer->Fill(cream, 1, 4, 16, 15, 0);
					buffer->Unlock(0x8001);
				}
				if (buffer->Lock(0x8004))
				{
					buffer->DrawLine(1, 4, 15, 4, black, 1);
					buffer->DrawLine(1, 5, 1, 14, black, 1);
					buffer->DrawLine(2, 14, 15, 14, black, 1);
					buffer->DrawLine(15, 5, 15, 13, black, 1);
					buffer->DrawLine(3, 3, 8, 3, cream, 1);
					buffer->DrawLine(3, 2, 8, 2, black, 1);
					buffer->DrawLine(2, 3, 2, 4, black, 1);
					buffer->DrawLine(9, 3, 9, 4, black, 1);
					buffer->DrawLine(6, 6, 6, 12, black, 1);
					buffer->DrawLine(7, 12, 12, 12, black, 1);
					buffer->DrawLine(5, 7, 7, 7, black, 1);
					buffer->DrawLine(4, 8, 8, 8, black, 1);
					buffer->Unlock(0x8004);
				}
				break;
		}
	}
	return true;
}
#pragma code_seg()
