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
};

class cRZVariant : public cIGZVariant
{
public:
	cRZVariant();   // 0x009166D4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
	virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
	virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
	virtual void Slot12(); virtual void Slot13();
	virtual void SetValUint8(uint8_t value);
	virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
	virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
	virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
	virtual void Slot24(); virtual void Slot25();
	virtual void SetValUint32(uint32_t value);
	virtual void Slot27(); virtual void Slot28();
	virtual void SetValSint32(int32_t value);
private:
	uint8_t data[0x14 - 4];
};

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
	virtual bool GetFade(uint8_t &red, uint8_t &green, uint8_t &blue, uint8_t &alpha) = 0;   // slot 4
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
	virtual void vfn_0x0c_0099C498() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;     // +0x10
	virtual cIGZDrawContext *BeginDraw() = 0;     // +0x14
	virtual void EndDraw() = 0;               // +0x18
};


__forceinline uint32_t MakePackedColor_0099C498(uint8_t alpha, uint8_t red, uint8_t green, uint8_t blue)
{
	return (((((alpha << 8) + red) << 8) + green) << 8) + blue;
}

// the graphic system, looked up once
extern cIGZGraphicSystem *gGraphicSystem_0099C498;   // 0x00BAC058

// draws the window's surface on its parent's buffer (or on the screen's)
#pragma code_seg(".text$0099C498")
bool cGZWin::PlotPresent()
{
	if (!surface)
		return true;
	cIGZBuffer *buffer = NULL;
	cRZRect target = rectB8;
	if (GetFlag(0x4000000) && parent)
	{
		cGraphicSystemPtr graphics;
		if (graphics)
			buffer = static_cast<cIGZGraphicSystem *>(graphics)->ActiveDrawBuffer();
		target = areaAbsolute;
		SetFlag(0x4000000, false);
	}
	else if (parent && parent->GetBufferToDrawTo())
		buffer = parent->GetBufferToDrawTo();
	else
	{
		if (!gGraphicSystem_0099C498)
		{
			cGraphicSystemPtr graphics;
			gGraphicSystem_0099C498 = graphics;
		}
		if (gGraphicSystem_0099C498)
			buffer = gGraphicSystem_0099C498->ActiveDrawBuffer();
	}
	cIGZBufferPixels *pixels = NULL;
	if (buffer->QueryInterface(0xAB300B2B, (void **)&pixels))
	{
		cIGZDrawContext *draw = pixels->BeginDraw();
		draw->ClipReset();
		draw->OffsetAbsolute(cRZPoint(0, 0));
		draw->PushState();
		draw->SetAlphaBlend(GetFlag(4));
		draw->SetBltModulate(GetFlag(4));
		if (GetFlag(8))
			draw->SetColor(shadeColor);
		else
			draw->SetColor(0xFFFFFFFF);
		cIGZWinSurfaceFade *fade = NULL;
		uint8_t red, green, blue, alpha;
		if (surface->QueryInterface(0x86D72B57, (void **)&fade) && fade->GetFade(red, green, blue, alpha))
		{
			if (GetFlag(8))
				draw->SetColor(MakePackedColor_0099C498(alpha, shadeColor.Red(), shadeColor.Green(), shadeColor.Blue()));
			else
				draw->SetColor(MakePackedColor_0099C498(alpha, red, green, blue));
		}
		draw->Blt(surface, rect24, target);
		draw->PopState();
		pixels->EndDraw();
		if (fade)
			fade->Release();
	}
	else if (buffer->Lock(0x8010))
	{
		buffer->Blt(surface, rect24, target, (const cRZRect *)0);
		buffer->Unlock(0x8010);
	}
	if (pixels)
		pixels->Release();
	return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
