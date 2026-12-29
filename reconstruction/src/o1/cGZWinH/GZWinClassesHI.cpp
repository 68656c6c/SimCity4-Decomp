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

template <class T> __forceinline void SafeReleaseP(T **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = 0;
	}
}

// ---- two list-owning windows laid out as interface (+0) and cGZWin (+4); only the
// smallest methods are written. H: iid 0x032F0B3C (vtables 0xAE3A44, 0xAE37E8),
// I: iid 0xA13351B8 (vtables 0xAE3FE4, 0xAE3D88).
class cIGZWinH : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class cGZWinH : public cIGZWinH, public cGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	bool SetObj(cIGZUnknown *obj);
	void SetInt12C(int32_t v);
	void SetInt130(int32_t v);

protected:
	uint8_t padH_[0x114 - 0xDC];
	cIGZUnknown *obj114;   // +0x114
	uint8_t padH2_[0x12C - 0x118];
	int32_t int12C;        // +0x12C
	int32_t int130;        // +0x130
};

#pragma code_seg(".text$009D6066")
bool cGZWinH::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x032F0B3C)
		return cGZWin::QueryInterface(iid, outPtr);
	if (!outPtr)
		return false;
	*outPtr = static_cast<cIGZWinH *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009D60A0")
bool cGZWinH::SetObj(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (obj114)
		obj114->Release();
	obj114 = obj;
	return true;
}

#pragma code_seg(".text$009D65E6")
void cGZWinH::SetInt12C(int32_t v)
{
	int12C = v;
}

#pragma code_seg(".text$009D65F3")
void cGZWinH::SetInt130(int32_t v)
{
	int130 = v;
}

class cIGZWinI : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class cGZWinI : public cIGZWinI, public cGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Shutdown();

protected:
	uint8_t padI_[0xE4 - 0xDC];
	cIGZUnknown *objE4;    // +0xE4
	cIGZUnknown *objE8;    // +0xE8
};

#pragma code_seg(".text$009D6CD4")
bool cGZWinI::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0xA13351B8)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinI *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009D6D9C")
bool cGZWinI::Shutdown()
{
	SafeReleaseP(&objE8);
	SafeReleaseP(&objE4);
	return cGZWin::Shutdown();
}
#pragma code_seg()
