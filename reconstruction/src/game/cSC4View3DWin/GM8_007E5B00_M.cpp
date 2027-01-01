#include "cSC4View3DWin.h"

namespace nsGZWinUtils { bool SetWindowEnabled(cIGZWin *window, uint32_t id, bool enabled); }   // 0x009AFD73

#pragma code_seg(".text$007E5B00")
void cSC4View3DWin::UpdateZoomButtons()
{
	nsGZWinUtils::SetWindowEnabled(mainWindow, 0x4992046a, CanZoomIn());
	nsGZWinUtils::SetWindowEnabled(mainWindow, 0xe9920494, CanZoomOut());
}
#pragma code_seg()
