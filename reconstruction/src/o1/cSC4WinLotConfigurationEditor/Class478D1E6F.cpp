// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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
};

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

#pragma warning(disable: 4716)

// ---- cClass478D1E6F (name from the function list): a plain filled window with a
// tiny interface (iid 0x678D1E84, AsIGZWin only) at +0xD8. Its vtable is 0xAD6AA0.

class cIGZClass678D1E84 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
};

class cClass478D1E6F : public cGZWin, public cIGZClass678D1E84
{
public:
	cClass478D1E6F();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual ~cClass478D1E6F();
	virtual cIGZWin *AsIGZWin();
};

#pragma code_seg(".text$0095B9A1")
cClass478D1E6F::~cClass478D1E6F()
{
	cGZWin::Shutdown();
}

#pragma code_seg(".text$0095B9C1")
bool cClass478D1E6F::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x678D1E84)
	{
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIGZClass678D1E84 *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$0095B9F8")
bool cClass478D1E6F::DoMessage(cGZMessage &msg)
{
	if (msg.type == 7 || msg.type == 0xA || msg.type == 0xD)
	{
		msg.data1 += GetL();
		msg.data2 += GetT();
	}
	if (parent)
		return parent->DoMessage(msg);
	return false;
}

#pragma code_seg(".text$0095BA43")
bool cClass478D1E6F::GZPaint()
{
	member6C->SetColor(GetFillColorRGB());
	member6C->Fill(rect24);
	return true;
}

#pragma code_seg(".text$0095BA6F")
cIGZWin *cClass478D1E6F::AsIGZWin()
{
	return this;
}

#pragma code_seg(".text$0095BAB3")
cClass478D1E6F::cClass478D1E6F()
{
}

#pragma code_seg(".text$009CD75C")
bool cClass478D1E6F::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	cGZMessage msg;
	msg.data3 = 0;
	msg.data1 = key;
	msg.type = 5;
	msg.data2 = modifiers;
	return notificationTarget->DoMessage(msg);
}

#pragma code_seg(".text$009CD789")
bool cClass478D1E6F::GZOnKeyUp(uint32_t key, uint32_t modifiers)
{
	cGZMessage msg;
	msg.data3 = 0;
	msg.data1 = key;
	msg.type = 6;
	msg.data2 = modifiers;
	return notificationTarget->DoMessage(msg);
}
#pragma code_seg()
