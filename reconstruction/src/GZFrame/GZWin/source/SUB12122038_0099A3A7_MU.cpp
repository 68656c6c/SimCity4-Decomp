// flags: o1
#include "cGZWinGen.h"
#include "cIGZCursor.h"

#pragma code_seg(".text$0099A3A7")
bool cGZWinGen::GZOnMouseMove(int32_t x, int32_t y, uint32_t flags)
{
	if (sizeMode == 0)
	{
		int32_t hit = calc_size_mode(x, y);
		if ((genFlags & 2) && (genFlags & 1) && cursorSizeMode != hit)
		{
			cIGZCursorManager *cm = GetCursorManager();
			if (cm)
			{
				cursorSizeMode = hit;
				cIGZCursor *cur;
				switch (hit)
				{
				case 1:
					cur = cm->GetCursor(1);
					break;
				case 6:
				case 9:
					cur = cm->GetCursor(9);
					if (!cur)
						cur = cm->GetCursor(0x11);
					break;
				case 7:
				case 8:
					cur = cm->GetCursor(7);
					if (!cur)
						cur = cm->GetCursor(0x11);
					break;
				case 4:
				case 5:
					cur = cm->GetCursor(8);
					if (!cur)
						cur = cm->GetCursor(0x11);
					break;
				case 2:
				case 3:
					cur = cm->GetCursor(10);
					if (!cur)
						cur = cm->GetCursor(0x11);
					break;
				default:
					cur = baseCursor;
					if (!cur)
						cur = cm->GetCursor(1);
					break;
				}
				if (cur)
					cGZWin::SetCursor(cur, true);
			}
		}
		return true;
	}
	// unknownA0 and unknownA4: where the mouse button went down (stored by 0x0099A361); moved along below while the right or the bottom edge is dragged
	int32_t dx = x - unknownA0;
	int32_t dy = y - unknownA4;
	cRZRect rc = *GetArea();
	switch (sizeMode)
	{
	case 1:
		rc.left += dx;
		rc.right += dx;
		rc.top += dy;
		rc.bottom += dy;
		break;
	case 4:
		rc.top += dy;
		break;
	case 6:
		rc.left += dx;
		rc.top += dy;
		break;
	case 3:
		rc.right += dx;
		unknownA0 += dx;
		break;
	case 7:
		rc.top += dy;
		rc.right += dx;
		unknownA0 += dx;
		break;
	case 2:
		rc.left += dx;
		break;
	case 5:
		rc.bottom += dy;
		unknownA4 += dy;
		break;
	case 8:
		rc.left += dx;
		rc.bottom += dy;
		unknownA4 += dy;
		break;
	case 9:
		rc.right += dx;
		rc.bottom += dy;
		unknownA0 += dx;
		unknownA4 += dy;
		break;
	default:
		return true;
	}
	cGZWin::SetArea(rc);
	if (sizeMode == 1)
		InvalidateAllParents();
	else
		InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
