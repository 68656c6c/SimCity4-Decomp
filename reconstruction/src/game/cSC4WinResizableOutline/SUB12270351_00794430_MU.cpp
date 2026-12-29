// (game code, /O2) f152: a window class of the game (constructor 0x794430; name inferred)
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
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

class cIGZFont_00794430;

// The three colours are native colours; 0xFFFFFF01 (-255) means "not set", Init (00794AA0) then picks the default.
class cSC4WinResizableOutline_00794430 : public cGZWin
{
public:
	cSC4WinResizableOutline_00794430();
	virtual bool Init();   // [4] 00794AA0
	virtual bool Shutdown();   // [5] 007941F0
	virtual bool GZPaint();   // [88] 00794BF0
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // [134] 00794760
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // [136] 00794220
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // [138] 007947D0
	virtual ~cSC4WinResizableOutline_00794430();   // [148] 00794490

protected:
	bool flagD8_00794430;   // +0xD8
	bool flagD9_00794430;   // +0xD9
	bool repaintParents_00794430;   // +0xDA
	uint32_t resizeType_00794430;   // +0xDC
	uint32_t color0_00794430;   // +0xE0
	uint32_t color1_00794430;   // +0xE4
	uint32_t color2_00794430;   // +0xE8
	uint32_t cursorType_00794430;   // +0xEC
	cRZPoint lastMouse_00794430;   // +0xF0
	cIGZFont_00794430 *font_00794430;   // +0xF8
};

inline cSC4WinResizableOutline_00794430::~cSC4WinResizableOutline_00794430() {}

#pragma code_seg(".text$00794430")
cSC4WinResizableOutline_00794430::cSC4WinResizableOutline_00794430()
	: flagD8_00794430(true), flagD9_00794430(true), repaintParents_00794430(false), resizeType_00794430(0),
	  color0_00794430(-255), color1_00794430(-255), color2_00794430(-255), cursorType_00794430(0), lastMouse_00794430(0, 0), font_00794430(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
