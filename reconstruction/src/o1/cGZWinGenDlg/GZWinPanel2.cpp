// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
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
#include "cIGZWinSlider.h"
#include "cIGZFont.h"
#include "cIGZWinBtn.h"
#include "cIGZWinOptGrp.h"
#include "cIGZWinScrollbar.h"
#include "cIGZWinSpinner.h"
#include "cIGZFontService.h"
#include "cGZWinPanel.h"

// ---- a panel window (name inferred): a cGZWin (+0) with an interface at +0xD8
// that creates controls through the control manager (RZGetFontService(), 0x913C72)
// and adds them as children. vtables 0xAE0240 (window), 0xAE01E8 (interface).

template <class T> __forceinline void SafeReleaseP(T **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = 0;
	}
}

// objects created here (constructors in other files)
class cIGZUnk : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cIGZWinEditLike : public cIGZUnk
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20();
	virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26();
	virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32();
	virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37();
	virtual void SetFont(cIGZFont *font);   // slot 38
};
class cClass00000598 : public cGZWin, public cIGZWinEditLike
{
public:
	cClass00000598(uint32_t a);   // 0x009CA883
	uint8_t pad[0x168 - 0xDC];
};

class cIGZWinIface0B : public cIGZUnk
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void S9(); virtual void S10();
	virtual void SetFont(cIGZFont *font);   // slot 11
};
class cClass0000059B : public cGZWin, public cIGZWinIface0B
{
public:
	cClass0000059B(uint32_t a);   // 0x009CF772
	uint8_t pad[0x13C - 0xDC];
};

class cIGZObjA : public cIGZUnknown
{
public:
	virtual void S3(); virtual void S4(); virtual void S5();
	virtual uint32_t Get6(uint32_t a);
	virtual uint32_t Get7(uint32_t a);
};
class cIGZWinIface09 : public cIGZUnk
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8();
	virtual void SetFont(cIGZFont *font);   // slot 9
	virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
	virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21();
	virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
	virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33();
	virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
	virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45();
	virtual void S46(); virtual void S47(); virtual void S48();
	virtual void SetX49(uint32_t value);   // slot 49
};
class cClass231A1C58 : public cGZWin, public cIGZWinIface09
{
public:
	cClass231A1C58(uint32_t a);   // 0x009C01AF
	uint8_t pad[0x290 - 0xDC];
	
};

class cClassA : public cGZWin { public: cClassA(); uint8_t pad[0x260 - 0xD8]; };   // 0x009BA988
class cClassB : public cGZWin { public: cClassB(); uint8_t pad[0x268 - 0xD8]; };   // 0x009B9DED
class cClassC : public cGZWin { public: cClassC(); uint8_t pad[0x254 - 0xD8]; };   // 0x009BA033

typedef void (*PanelCallback)(uint32_t command, uint32_t data, void *context);

// (a rectangle with a user-written copy constructor, as the by-value result)
struct cRectRet : cRZRect
{
	cRectRet() {}
	__forceinline cRectRet(const cRectRet &o)
	{
		left = o.left;
		top = o.top;
		right = o.right;
		bottom = o.bottom;
	}
};

extern const cRZRect gPanelRect;   // 0x00B17C34

// (a cRZString constructed by 0x578390 and destroyed inline: the string alone)
struct cStrTmp
{
	cStrTmp();
	~cStrTmp() {}
	void *vptr;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg(".text$009C2307")
bool cGZWinPanel::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	BeginDrag(x, z);
	if (GetFlag(0x100))
		SetFlag(0x400, true);
	CaptureMouse();
	return true;
}

#pragma code_seg(".text$009C2348")
bool cGZWinPanel::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (GetFlag(0x400))
		SetFlag(0x400, false);
	ReleaseMouse();
	return true;
}

#pragma code_seg(".text$009C2379")
bool cGZWinPanel::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (GetFlag(0x100))
	{
		if (GetFlag(0x400))
			GZWinOffset(x - unknownA0, z - unknownA4);
		return true;
	}
	WindowToWindowCoordinates(GetParentWin(), x, z);
	return SendMsg(GetParentWin(), 0xD, x, z, flags);
}

#pragma code_seg()
