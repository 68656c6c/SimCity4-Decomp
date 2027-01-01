#include "cSC4View3DWin.h"

class cISC4WinCatalogView : public cIGZUnknown {};   // only the cIGZUnknown part is used here
cISC4WinCatalogView *CreateCatalogView(uint32_t catalogID, uint32_t, int32_t, uint32_t menuID);   // 0x0078F100

#pragma code_seg(".text$007EC6E0")
void cSC4View3DWin::DoZoneCatalogView(cIGZWin *parent, uint32_t buttonID, uint32_t menuID, uint32_t catalogType, CatalogState *state)
{
	cRZAutoRefCount<cISC4WinCatalogView> view(CreateCatalogView(0x2a3858e4, catalogType, 0, menuID));
	InvokeTertiaryMenu(menuID + 0x8a3f003f, parent, buttonID, view, 0x14215ed1, state);
}
#pragma code_seg()
