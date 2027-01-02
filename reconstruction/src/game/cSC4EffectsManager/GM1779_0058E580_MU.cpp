#include "cSC4EffectsManager.h"
#include "cIGZFramework.h"
#include "cIGZWinMgr.h"
#include "cISC4Simulator.h"
#include "SC4ViewUtilities.h"

// The flags of an effect as bits. The name of the bit is ours. With a shift and a mask cl takes other registers.
struct cEffectFlags_0058E580 { uint32_t pad_bit0 : 5; uint32_t followsPointer : 1; bool FollowsPointer() const { return followsPointer; } };

// cRZSysServPtr<cIGZWinMgr, 0x5A4, 0xA417445E> of the game
struct WinPtr_0058E580
{
	WinPtr_0058E580() : p(0) {}
	~WinPtr_0058E580();                                    // 0x004177F0
	cIGZWinMgr *operator->() const { return p; }
	cIGZWinMgr *p;
};
cIGZFramework *RZGetFramework();                       // 0x008793EC
extern cISC4Simulator *gSimulator_0058E580;            // 0x00B43D5C
extern SC4ViewUtilities *DAT_00b43dd8_0058E580;
extern float DAT_00b22c5c_0058E580;                    // value of an unset vector component, as in 0x0058F720

#pragma code_seg(".text$0058E580")
// Gives the time to the effects that run. The ones with flag 5 of their description also get the ray through the mouse pointer.
void cSC4EffectsManager::DoAnimationTick(uint32_t microseconds)
{
	if (gSimulator_0058E580)
		microseconds = (uint32_t)(gSimulator_0058E580->GetAnimationTimeDilation() * (float)microseconds);
	pendingTicks += microseconds;
	pendingTime = (float)((double)pendingTicks * 1e-06);
	WinPtr_0058E580 winMgr;
	cIGZFramework *framework = RZGetFramework();
	if (framework)
		framework->GetSystemService(0xa417445e, 0x5a4, reinterpret_cast<void **>(&winMgr));
	cS3DVector3 origin(DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580);
	cS3DVector3 direction(DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580, DAT_00b22c5c_0058E580);
	int32_t x, y;
	winMgr->GetCursorScreenPosition(x, y);
	DAT_00b43dd8_0058E580->ViewportPositionToRay(x, y, &origin.x, &direction.x);
	for (uint32_t i = 0; i < activeVisualEffects.size(); i++)
	{
		int index = activeVisualEffects[i];
		if (visualEffects[index]->IsStarted())
		{
			if (reinterpret_cast<const cEffectFlags_0058E580 &>(visualEffects[index]->flags).FollowsPointer())
				visualEffects[index]->SetVectorParams(9, &origin, 2);
			visualEffects[index]->ApplyEffect((float)((double)microseconds * 1e-06));
		}
	}
}
#pragma code_seg()
