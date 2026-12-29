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
#include <vector>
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

// a width and height
struct cGZWinSize_0099EA70
{
	bool operator==(const cGZWinSize_0099EA70 &other) const;   // 0x00798070
	int32_t width, height;
};
inline bool cGZWinSize_0099EA70::operator==(const cGZWinSize_0099EA70 &other) const   // 0x00798070
{
	return width == other.width && height == other.height;
}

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
};

bool InvalidateChildCallback_0099EA70(cIGZWin *parent, uint32_t id, void *object, void *context);   // 0x0099B9AC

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


// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};


#pragma code_seg()

// the fade-out window left behind when a private buffer is released
class cGZFadeTmpWin_0099EA70 : public cGZWin
{
public:
	cGZFadeTmpWin_0099EA70();                 // 0x0099EA30
	void StartFade(cGZWin *target);  // 0x0099CBB0
};

#pragma code_seg(".text$0099EA70")
bool cGZWin::PrivateBuffer(bool value)
{
	bool result = false;
	if (value)
	{
		for (cIGZWin *win = GetParentWin(); win; win = win->GetParentWin())
		{
			if (!win->IsVisible())
			{
				value = false;
				break;
			}
		}
	}
	if (value)
	{
		flags |= 0x10000;
		if (surface)
		{
			cGZWinSize_0099EA70 size;
			size.width = area.Width();
			size.height = area.Height();
			const cRZRect *rect = surface->GetBufferArea();
			cGZWinSize_0099EA70 surfaceSize;
			surfaceSize.width = rect->Width();
			surfaceSize.height = rect->Height();
			if (surfaceSize == size)
			{
				result = true;
				goto finish;
			}
		}
		if (SetSurfaceSize(area.Width(), area.Height()))
		{
			if (GetFlag(0x20000))
				SetSurfaceEffect(true);
			SetArea(area.left, area.top, area.right, area.bottom);
			result = true;
		}
	}
	else if (surface)
	{
		if (surface->IsReady())
		{
			bool fade = false;
			if (GetFlag(0x20) && GetFlag(0x400000))
			{
				cIGZVariant *param = NULL;
				if (GetParam(0xE6E998FE, &param))
				{
					param->Release();
					param = NULL;
				}
				else
					fade = true;
				SetFlag(0x400000, false);
				for (cIGZWin *win = GetParentWin(); win; win = win->GetParentWin())
				{
					if (!win->IsVisible())
					{
						fade = false;
						break;
					}
				}
			}
			if (fade)
			{
				cGZFadeTmpWin_0099EA70 *fadeWin = new cGZFadeTmpWin_0099EA70;
				fadeWin->SetFlag(4, true);
				fadeWin->StartFade(this);
			}
			else
				surface->Shutdown();
		}
		surface->Release();
		surface = NULL;
		result = true;
	}
	else
		result = true;
finish:
	SetBufferToDrawToRecursive();
	UpdateChildVisibility(GetFlag(1));
	InvalidateSelfAndParents();
	return result;
}
#pragma code_seg()
// submitted: noratheexplora
// improves: 0099EA70
// needs-merge-with: src/o1/cGZWin/GZWin.cpp
// submitted: noratheexplora; model Claude Opus 5.6
