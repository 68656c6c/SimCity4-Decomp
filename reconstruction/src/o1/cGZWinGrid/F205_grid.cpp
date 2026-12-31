// flags: o1
#include "cGZWinGrid.h"
#include "cIGZWinMgr.h"

#pragma code_seg()
#pragma code_seg(".text$009A7826")
bool cGZWinGrid::GZOnMouseUpL(int32_t x, int32_t z, uint32_t mouseFlags)
{
	if (IsMouseCaptured() && IsFlagSet(0x40000))
	{
		if (!IsPointInWindowWindowCoordinates(x, z))
			return true;
		cIGZWin *bar;
		cGZMessage msgV;
		if (scrollBarV)
		{
			int32_t px = x;
			int32_t pz = z;
			bar = scrollBarV->AsIGZWin();
			WindowToWindowCoordinates(bar, px, pz);
			if (px >= 0 && pz >= 0 && px < bar->GetW() && pz < bar->GetH())
			{
				winMgr->GZSetCapture(bar);
				msgV.type = 0xA;
				msgV.data1 = px;
				msgV.data2 = pz;
				msgV.data3 = mouseFlags;
				bool result = bar->DoMessage(msgV);
				CaptureMouse();
				return result;
			}
		}
		if (scrollBarH)
		{
			int32_t px = x;
			int32_t pz = z;
			bar = scrollBarH->AsIGZWin();
			WindowToWindowCoordinates(bar, px, pz);
			if (px >= 0 && pz >= 0 && px < bar->GetW() && pz < bar->GetH())
			{
				winMgr->GZSetCapture(bar);
				cGZMessage msg;
				msg.type = 0xA;
				msg.data1 = px;
				msg.data2 = pz;
				msg.data3 = mouseFlags;
				bool result = bar->DoMessage(msg);
				CaptureMouse();
				return result;
			}
		}
		CursorHitTestResult result;
		CellCoordinates cell;
		if (!DoCursorHitTest(x, z, result, cell))
			return true;
		{
		cGZMessage msgF;
		msgF.data3 = 0;
		lastHit.cell.column = cell.column;
		lastHit.cell.row = cell.row;
		lastHit.result = result.value;
		msgF.data1 = (uint32_t)static_cast<cIGZWinGrid *>(this);
		msgF.data2 = (uint32_t)&lastHit.result;
		msgF.type = 0x9A1552D3;
		SendMsg(notificationTarget, msgF);
		}
	}
	return true;
}
#pragma code_seg()
