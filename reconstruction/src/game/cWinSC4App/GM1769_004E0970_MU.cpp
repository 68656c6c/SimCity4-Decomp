#include "cIGZGraphicSystem.h"
#include "cIGZGraphicSystem2.h"
#include "cIGZCheatCodeManager.h"
#include "cIGZMessageServer2.h"
#include "cSC4View3DWin.h"
#include "cWinSC4App.h"

class cClient_0xF4_004E0970 : public cIGZUnknown   // the object at +0xF4, its class is not known
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c(cRZString *text) = 0;
};

extern cIGZCheatCodeManager *DAT_00b43cac_004E0970;
extern cIGZMessageServer2 *DAT_00b43ccc_004E0970;

#pragma code_seg(".text$004E0970")
bool cWinSC4App::Shutdown()
{
	if (IsInitialized())
	{
		SetInitialized(false);
		if (field_0xF8)
		{
			field_0xF8->Release();
			field_0xF8 = 0;
		}
		cIGZCheatCodeManager *cheatCodes = DAT_00b43cac_004E0970;
		if (cheatCodes)
		{
			cheatCodes->RemoveNotification(reinterpret_cast<cIGZMessageTarget *>(static_cast<cIGZWin *>(this)), 0);   // the window is the target: slot 3 is its DoMessage
			cheatCodes->UnregisterCheatCode(0xea5edb88);
		}
		if (DAT_00b43ccc_004E0970)
			DAT_00b43ccc_004E0970->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2a9496c9);
		if (mView3D)
		{
			mView3D->Shutdown();
			mView3D->Release();
			mView3D = 0;
		}
		if (mGraphicSystem)
		{
			mGraphicSystem->Release();
			mGraphicSystem = 0;
		}
		if (mGraphicSystem2)
		{
			mGraphicSystem2->Release();
			mGraphicSystem2 = 0;
		}
		if (field_0xF4)
		{
			static_cast<cClient_0xF4_004E0970 *>(field_0xF4)->vfn_0x1c(&field_0x11C);
			field_0xF4->Release();
			field_0xF4 = 0;
		}
		SetInitialized(true);
		cGZWin::Shutdown();
	}
	return true;
}
#pragma code_seg()
