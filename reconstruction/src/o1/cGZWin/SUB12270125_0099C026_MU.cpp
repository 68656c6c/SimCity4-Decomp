// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"

// (the value slots used here; each type has GetVal(), GetVal(&) and SetVal)
class cIGZVariant : public cIGZUnknown
{
public:
	virtual void Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
	virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0;
	virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
	virtual void Slot12() = 0; virtual void Slot13() = 0;
	virtual void SetValUint8(uint8_t value) = 0;     // slot 14
	virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
	virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
	virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
	virtual void Slot24() = 0; virtual void Slot25() = 0;
	virtual void SetValUint32(uint32_t value) = 0;   // slot 26
	virtual void Slot27() = 0; virtual void Slot28() = 0;
	virtual void SetValSint32(int32_t value) = 0;    // slot 29
	virtual void Slot30_0099C026() = 0;
	virtual void Slot31() = 0;
	virtual void Slot32() = 0;
	virtual void Slot33() = 0;
	virtual void Slot34() = 0;
	virtual void Slot35_0099C026() = 0;
	virtual void Slot36_0099C026() = 0;
	virtual void Slot37_0099C026() = 0;
	virtual void Slot38_0099C026() = 0;
	virtual void Slot39_0099C026() = 0;
	virtual void Slot40_0099C026() = 0;
	virtual void Slot41_0099C026() = 0;
	virtual void Slot42_0099C026() = 0;
	virtual void Slot43_0099C026() = 0;
	virtual void Slot44_0099C026() = 0;
	virtual void Slot45_0099C026() = 0;
	virtual void Slot46() = 0;
	virtual void Slot47() = 0;
	virtual void Slot48() = 0;
	virtual void Slot49() = 0;
	virtual void Slot50() = 0;
	virtual void Slot51_0099C026() = 0;
	virtual void Slot52_0099C026() = 0;
	virtual void Slot53_0099C026() = 0;
	virtual void Slot54_0099C026() = 0;
	virtual void Slot55_0099C026() = 0;
	virtual void Slot56_0099C026() = 0;
	virtual void Slot57_0099C026() = 0;
	virtual void Slot58_0099C026() = 0;
	virtual void Slot59_0099C026() = 0;
	virtual void Slot60_0099C026() = 0;
	virtual void Slot61_0099C026() = 0;
	virtual void Slot62() = 0;
	virtual void Slot63() = 0;
	virtual void Slot64_0099C026() = 0;
	virtual uint8_t *AsUint8() = 0;     // slot 65
	virtual void Slot66_0099C026() = 0;
	virtual void Slot67_0099C026() = 0;
	virtual void Slot68_0099C026() = 0;
	virtual void Slot69_0099C026() = 0;
	virtual void Slot70_0099C026() = 0;
	virtual void Slot71_0099C026() = 0;
	virtual void Slot72_0099C026() = 0;
	virtual uint32_t *AsUint32() = 0;   // slot 73
	virtual void Slot74_0099C026() = 0;
	virtual int32_t *AsSint32() = 0;    // slot 75
};

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha) = 0;   // slot 3
	virtual bool GetFade_0099C026(uint8_t &red, uint8_t &green, uint8_t &blue, uint8_t &alpha) = 0;   // slot 4
};

//@DEF_BEGIN
#pragma code_seg()
//@DEF_END




// (cRZSysServPtr, under a name of its own as elsewhere: these calls go to the
// game-code copies of its constructors and of its destructor, 0x004495C0)
template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame();
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
protected:
	T *srv;
};


typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720


// (a buffer's drawing access)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0099C026_0099C026() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;     // +0x10
	virtual cIGZDrawContext *BeginDraw_0099C026() = 0;     // +0x14
	virtual void EndDraw_0099C026() = 0;               // +0x18
};


// advances a running fade: the surface's alpha follows the time since the start
#pragma code_seg(".text$0099C026")
void cGZWin::FadeStep()
{
	if ((flags & 0x20) && (flags & 0x10000))
	{
		cIGZVariant *variant = NULL;
		if (GetParam(0xE6E998FD, &variant))
		{
			int32_t period = *variant->AsSint32();
			variant->Release();
			variant = NULL;
			if (period)
			{
				if (GetParam(0xE6E998FB, &variant))
				{
					uint8_t target = *variant->AsUint8();
					variant->Release();
					variant = NULL;
					if (GetParam(0xE6E998FC, &variant))
					{
						uint32_t start = *variant->AsUint32();
						variant->Release();
						variant = NULL;
						uint32_t elapsed = clock() - start;
						double value = elapsed * 255.0 / period + target;
						uint8_t alpha;
						if (value >= 0.0 && value < 256.0)
							alpha = (uint8_t)value;
						else
						{
							GetParam(0xE6E998FD, &variant);
							variant->SetValSint32(0);
							variant->Release();
							alpha = value >= 0.0 ? 255 : 0;
						}
						if ((flags & 0x20) && (flags & 0x10000) && surface)
						{
							cIGZWinSurfaceFade *fade = NULL;
							if (surface->QueryInterface(0x86D72B57, (void **)&fade))
							{
								fade->SetFade(0xFF, 0xFF, 0xFF, alpha);
								fade->Release();
							}
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
