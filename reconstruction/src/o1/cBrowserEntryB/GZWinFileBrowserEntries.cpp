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

// ---- small record types of the file browser (names inferred; the original
// builds each string with the game-code copy of cRZString's constructor at
// 0x00578390 and destroys it with the library destructor).

struct cBrowserString
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	void Destroy() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
};

struct cBrowserEntryA
{
	cBrowserEntryA();    // 0x009A1EE6
	~cBrowserEntryA();   // 0x009A1DB8
	uint32_t a, b, c;
	cBrowserString s1;   // +0xC
	cBrowserString s2;   // +0x20
	cBrowserString s3;   // +0x34
};

struct cBrowserEntryB
{
	cBrowserEntryB();    // 0x009A1F3C
	~cBrowserEntryB();   // 0x009A1F5B
	uint32_t a, b;
	cBrowserString s1;   // +0x8
	cBrowserString s2;   // +0x1C
	cBrowserString s3;   // +0x30
};

struct cBrowserEntryC
{
	cBrowserEntryC();    // 0x009A1F0F
	uint32_t a, b;
	cBrowserString s1;   // +0x8
};

struct cBrowserEntryD
{
	cBrowserEntryD();    // 0x009A1F25
	cBrowserString s1;   // +0x0
	uint32_t a, b, c;    // +0x14
};

#pragma code_seg(".text$009A1EE6")
cBrowserEntryA::cBrowserEntryA()
{
	a = 0;
	b = 0;
	c = 0;
	s1.Construct();
	s2.Construct();
	s3.Construct();
}

#pragma code_seg(".text$009A1DB8")
cBrowserEntryA::~cBrowserEntryA()
{
	s3.Destroy();
	s2.Destroy();
	s1.Destroy();
}

#pragma code_seg(".text$009A1F0F")
cBrowserEntryC::cBrowserEntryC()
{
	a = 0;
	b = 0;
	s1.Construct();
}

#pragma code_seg(".text$009A1F25")
cBrowserEntryD::cBrowserEntryD()
{
	s1.Construct();
	a = 0;
	b = 0;
	c = 0;
}

#pragma code_seg(".text$009A1F3C")
cBrowserEntryB::cBrowserEntryB()
{
	s1.Construct();
	s2.Construct();
	s3.Construct();
}

#pragma code_seg(".text$009A1F5B")
cBrowserEntryB::~cBrowserEntryB()
{
	s3.Destroy();
	s2.Destroy();
	s1.Destroy();
}

#pragma code_seg()
