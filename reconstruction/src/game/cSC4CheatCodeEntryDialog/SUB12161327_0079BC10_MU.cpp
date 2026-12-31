// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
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
// that creates controls through the control manager (RZGetFontService_0079BC10(), 0x913C72)
// and adds them as children. vtables 0xAE0240 (window), 0xAE01E8 (interface).

template <class T> __forceinline void SafeReleaseP_0079BC10(T **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = 0;
	}
}

// objects created here (constructors in other files)
class cIGZUnk_0079BC10 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cIGZWinEditLike_0079BC10 : public cIGZUnk_0079BC10
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10(); virtual void S6_0079BC10(); virtual void S7_0079BC10(); virtual void S8();
	virtual void S9_0079BC10(); virtual void S10_0079BC10(); virtual void S11_0079BC10(); virtual void S12(); virtual void S13_0079BC10(); virtual void S14_0079BC10();
	virtual void S15_0079BC10(); virtual void S16(); virtual void S17_0079BC10(); virtual void S18(); virtual void S19(); virtual void S20();
	virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26();
	virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30_0079BC10(); virtual void S31_0079BC10(); virtual void S32();
	virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_0079BC10();
	virtual void SetFont_0079BC10(cIGZFont *font);   // slot 38
};
class cClass00000598_0079BC10 : public cGZWin, public cIGZWinEditLike_0079BC10
{
public:
	cClass00000598_0079BC10(uint32_t a);   // 0x009CA883
	uint8_t pad[0x168 - 0xDC];
};

class cIGZWinIface0B_0079BC10 : public cIGZUnk_0079BC10
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10(); virtual void S6_0079BC10(); virtual void S7_0079BC10(); virtual void S8();
	virtual void S9_0079BC10(); virtual void S10_0079BC10();
	virtual void SetFont_0079BC10(cIGZFont *font);   // slot 11
};
class cClass0000059B_0079BC10 : public cGZWin, public cIGZWinIface0B_0079BC10
{
public:
	cClass0000059B_0079BC10(uint32_t a);   // 0x009CF772
	uint8_t pad[0x13C - 0xDC];
};

class cIGZObjA_0079BC10 : public cIGZUnknown
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10();
	virtual uint32_t Get6_0079BC10(uint32_t a);
	virtual uint32_t Get7_0079BC10(uint32_t a);
};
class cIGZWinIface09_0079BC10 : public cIGZUnk_0079BC10
{
public:
	virtual void S3(); virtual void S4(); virtual void S5_0079BC10(); virtual void S6_0079BC10(); virtual void S7_0079BC10(); virtual void S8();
	virtual void SetFont_0079BC10(cIGZFont *font);   // slot 9
	virtual void S10_0079BC10(); virtual void S11_0079BC10(); virtual void S12(); virtual void S13_0079BC10(); virtual void S14_0079BC10(); virtual void S15_0079BC10();
	virtual void S16(); virtual void S17_0079BC10(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21();
	virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
	virtual void S28(); virtual void S29(); virtual void S30_0079BC10(); virtual void S31_0079BC10(); virtual void S32(); virtual void S33();
	virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37_0079BC10(); virtual void S38(); virtual void S39_0079BC10();
	virtual void S40(); virtual void S41_0079BC10(); virtual void S42(); virtual void S43_0079BC10(); virtual void S44_0079BC10(); virtual void S45_0079BC10();
	virtual void S46_0079BC10(); virtual void S47(); virtual void S48();
	virtual void SetX49_0079BC10(uint32_t value);   // slot 49
};
class cClass231A1C58_0079BC10 : public cGZWin, public cIGZWinIface09_0079BC10
{
public:
	cClass231A1C58_0079BC10(uint32_t a);   // 0x009C01AF
	uint8_t pad[0x290 - 0xDC];
	
};

class cClassA_0079BC10 : public cGZWin { public: cClassA_0079BC10(); uint8_t pad[0x260 - 0xD8]; };   // 0x009BA988
class cClassB_0079BC10 : public cGZWin { public: cClassB_0079BC10(); uint8_t pad[0x268 - 0xD8]; };   // 0x009B9DED
class cClassC_0079BC10 : public cGZWin { public: cClassC_0079BC10(); uint8_t pad[0x254 - 0xD8]; };   // 0x009BA033

typedef void (*PanelCallback)(uint32_t command, uint32_t data, void *context);

// (a rectangle with a user-written copy constructor, as the by-value result)
struct cRectRet_0079BC10 : cRZRect
{
	cRectRet_0079BC10() {}
	__forceinline cRectRet_0079BC10(const cRectRet_0079BC10 &o)
	{
		left = o.left;
		top = o.top;
		right = o.right;
		bottom = o.bottom;
	}
};

extern const cRZRect gPanelRect_0079BC10;   // 0x00B17C34

// (a cRZString constructed by 0x578390 and destroyed inline: the string alone)
struct cStrTmp_0079BC10
{
	cStrTmp_0079BC10();
	~cStrTmp_0079BC10() {}
	void *vptr;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg(".text$0079BC10")
void cGZWinPanel::SetCallback(PanelCallback newCallback, void *newContext)
{
	callback = newCallback;
	context = newContext;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
