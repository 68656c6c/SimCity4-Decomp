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

// ---- cGZWinBMP (name from the Mac build's symbols and the interface ID
// 0xC12CEA13 = kGZIID_cIGZWinBMP): a window that draws a bitmap. It has a
// second base, cIGZWinBMP, at +0xD8.
class cIGZBitmap : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual int32_t GetWidth() = 0;    // slot 9
	virtual int32_t GetHeight() = 0;   // slot 10
	virtual void Unused11() = 0;
	virtual const cRZRect *GetRect() = 0;   // slot 12
};

void RZDrawBltEdge(cIGZDrawContext *draw, cIGZUnknown *bitmap, cRZRect *src, cRZRect *dst, bool flag);   // 0x008D8800

class cIGZWinBMP : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual void SetBMP(cIGZBitmap *bitmap) = 0;
	virtual bool GetBMP(uint32_t iid, void **outPtr) = 0;
	virtual void SetAlphaBlending(bool enable, float alpha) = 0;
	virtual void GetAlphaBlending(bool *enable, float *alpha) = 0;
	virtual void SetImageArea(const cRZRect *area) = 0;
	virtual void GetImageArea(cRZRect *area) = 0;
	virtual bool GetWinBMPFlag(uint32_t flag) = 0;
	virtual void SetWinBMPFlag(uint32_t flag, bool value) = 0;
};

class cGZWinBMP : public cGZWin, public cIGZWinBMP
{
public:
	cGZWinBMP();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009BC0B8 (override; not matched yet)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinBMP();
	virtual cIGZWin *AsIGZWin();
	virtual void SetBMP(cIGZBitmap *bitmap);
	virtual bool GetBMP(uint32_t iid, void **outPtr);
	virtual void SetAlphaBlending(bool enable, float alpha);
	virtual void GetAlphaBlending(bool *enable, float *alpha);
	virtual void SetImageArea(const cRZRect *area);
	virtual void GetImageArea(cRZRect *area);
	virtual bool GetWinBMPFlag(uint32_t flag);
	virtual void SetWinBMPFlag(uint32_t flag, bool value);
	void SetSourceBufferAreaFromWindowArea(const cRZRect *area);

protected:
	cIGZBitmap *bitmap;     // +0xDC
	bool alphaBlending;     // +0xE0
	float alpha;            // +0xE4
	cRZRect imageArea;      // +0xE8
	uint32_t bmpFlags;      // +0xF8
};

#pragma code_seg(".text$009BC0B8")
void cGZWinBMP::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
}
#pragma code_seg()
