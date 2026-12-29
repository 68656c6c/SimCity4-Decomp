// flags: o1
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

class cIGZIcon : public cIGZUnknown
{
public:
	virtual cIGZWin *GetWin() = 0;   // slot 3
};

class cIVoiceI : public cIGZUnknown
{
};

// (a service with a lookup in slot 5 and a voice factory in slot 7)
class cIGZService22C2EB1F : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void *GetObj(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIVoiceI *GetVoice(uint32_t id) = 0;   // slot 7
};
typedef cRZSysServPtrGame<cIGZService22C2EB1F, 0x22C2EB1F, 0xC2C2EB0F> cSvc22C2Ptr;   // 0x007B2480

// (an auto-reference whose assignment is out of line: 0x005447B0)
class cAutoRefV
{
public:
	cAutoRefV() : p(0) {}
	cAutoRefV &operator=(cIVoiceI *q);
	~cAutoRefV()
	{
		if (p)
			p->Release();
	}
	cIVoiceI *p;
};

// ---- f7: a popup-menu-like window (name inferred: "cGZWinItems"): a cGZWin (+0,
// vtable 0xAE3508) plus an interface at +0xD8 (vtable 0xAE3420, 57 slots), with
// a vector of 0x30-byte items at +0x18C. Offsets are absolute.
class cIGZItemsI : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0;
	virtual void ClearItems() = 0;
	virtual bool AddItem(const cIGZString &text, cIGZIcon *icon) = 0;
	virtual bool SetSel(int32_t idx, bool notify) = 0;
	virtual void S08() = 0;
	virtual bool Layout() = 0;
	virtual bool Relayout() = 0;
	virtual int32_t GetCount() = 0;
	virtual int32_t HitTest(int32_t x, int32_t z) = 0;
	virtual void SetItemEnabled(int32_t idx, bool value) = 0;
	virtual float GetF160() = 0;
	virtual float GetF164() = 0;
	virtual void S16() = 0;
	virtual void SetI15C(int32_t v) = 0;
	virtual void S18() = 0;
	virtual void S19() = 0;
	virtual void S20() = 0;
	virtual void S21() = 0;
	virtual void S22() = 0;
	virtual void S23() = 0;
	virtual void S24() = 0;
	virtual void S25() = 0;
	virtual void S26() = 0;
	virtual void S27() = 0;
	virtual void S28() = 0;
	virtual void S29() = 0;
	virtual int32_t GetCenterX() = 0;
	virtual int32_t GetCenterY() = 0;
	virtual void S32() = 0;
	virtual void S33() = 0;
	virtual void S34() = 0;
	virtual void S35(void *p) = 0;
	virtual void S36() = 0;
	virtual void SetColE0(uint8_t r, uint8_t g, uint8_t b) = 0;
	virtual void S38() = 0;
	virtual void SetColE4(uint8_t r, uint8_t g, uint8_t b) = 0;
	virtual void S40() = 0;
	virtual void SetColE8(uint8_t r, uint8_t g, uint8_t b) = 0;
	virtual void S42() = 0;
	virtual void SetI158(int32_t v) = 0;
	virtual void SetI168(int32_t v) = 0;
	virtual void SetI16C(int32_t v) = 0;
	virtual void SetArea(int32_t l, int32_t t, int32_t r, int32_t b) = 0;
	virtual int32_t S47(int32_t a, int32_t b, int32_t c, int32_t d) = 0;
	virtual void S48(int32_t a, int32_t b, int32_t c, int32_t d) = 0;
	virtual int32_t S49() = 0;
	virtual void S50() = 0;
	virtual void S51(int32_t a, int32_t b, int32_t c, int32_t d) = 0;
	virtual void S52() = 0;
	virtual void SetSizes(int32_t a, int32_t b) = 0;
	virtual void SendNotify(int32_t arg) = 0;
	virtual void SendNotifyCur() = 0;
	virtual bool SetObj188(cIGZUnknown *o) = 0;
};

// (an auto-reference with out-of-line members, as in the original)
class cAutoRefI
{
public:
	cAutoRefI() : p(0) {}
	cAutoRefI(cIGZIcon *q);   // 0x004F20C0
	cAutoRefI(const cAutoRefI &o);   // 0x004E4BB0
	cAutoRefI &operator=(const cAutoRefI &o);   // 0x00997392
	~cAutoRefI()
	{
		if (p)
			p->Release();
	}
	cIGZIcon *p;
};

struct cItemI
{
	cItemI(const cIGZString &t, cIGZIcon *i);   // 0x009D57DF
	cItemI(const cItemI &o);   // 0x009D582B
	cItemI &operator=(const cItemI &o);   // 0x009D58C5
	~cItemI();   // 0x009D5814
	cRZString text;       // +0
	cAutoRefI icon;       // +0x14
	bool enabled;         // +0x18
	float f1C;
	int32_t f20, f24, f28, f2C;
};

class cGZWinItems : public cGZWin, public cIGZItemsI
{
public:
	cGZWinItems();
	virtual ~cGZWinItems();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GZPaint();
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual void DrawFrame(int32_t l, int32_t t, int32_t r, int32_t b);   // slot 151, 0x009D4720
	virtual void Slot152();   // 0x009D4899
	virtual void S03();
	virtual void S04();
	virtual void ClearItems();
	virtual bool AddItem(const cIGZString &text, cIGZIcon *icon);
	virtual bool SetSel(int32_t idx, bool notify);
	virtual void S08();
	virtual bool Layout();
	virtual bool Relayout();
	virtual int32_t GetCount();
	virtual int32_t HitTest(int32_t x, int32_t z);
	virtual void SetItemEnabled(int32_t idx, bool value);
	virtual float GetF160();
	virtual float GetF164();
	virtual void S16();
	virtual void SetI15C(int32_t v);
	virtual void S18();
	virtual void S19();
	virtual void S20();
	virtual void S21();
	virtual void S22();
	virtual void S23();
	virtual void S24();
	virtual void S25();
	virtual void S26();
	virtual void S27();
	virtual void S28();
	virtual void S29();
	virtual int32_t GetCenterX();
	virtual int32_t GetCenterY();
	virtual void S32();
	virtual void S33();
	virtual void S34();
	virtual void S35(void *p);
	virtual void S36();
	virtual void SetColE0(uint8_t r, uint8_t g, uint8_t b);
	virtual void S38();
	virtual void SetColE4(uint8_t r, uint8_t g, uint8_t b);
	virtual void S40();
	virtual void SetColE8(uint8_t r, uint8_t g, uint8_t b);
	virtual void S42();
	virtual void SetI158(int32_t v);
	virtual void SetI168(int32_t v);
	virtual void SetI16C(int32_t v);
	virtual void SetArea(int32_t l, int32_t t, int32_t r, int32_t b);
	virtual int32_t S47(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual void S48(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual int32_t S49();
	virtual void S50();
	virtual void S51(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual void S52();
	virtual void SetSizes(int32_t a, int32_t b);
	virtual void SendNotify(int32_t arg);
	virtual void SendNotifyCur();
	virtual bool SetObj188(cIGZUnknown *o);
	int32_t sel;   // +0xDC
	int32_t colE0, colE4, colE8;    // +0xE0
	cAutoRefV voiceEC, voiceF0;   // +0xEC
	cRZString textF4;               // +0xF4
	int32_t i108, i10C, i110, i114, i118, i11C, i120, i124, i128;
	int32_t i12C, i130, i134, i138, i13C, i140, i144;
	bool b148, b149, b14A;
	int32_t i14C;
	bool b150, b151;
	int32_t i154, i158, i15C;
	float f160, f164;
	int32_t i168, i16C, i170, i174, i178, i17C, i180;
	bool b184;
	cIGZUnknown *obj188;
	cItemI *itemsRaw[3];   // +0x18C (a std::vector<cItemI>, set up by hand)
	int32_t Cnt() { return (cItemI *)itemsRaw[1] - (cItemI *)itemsRaw[0]; }
	std::vector<cItemI> &Items() { return *reinterpret_cast<std::vector<cItemI> *>(itemsRaw); }
};

#pragma code_seg()

#include <math.h>
float __cdecl Atan2X_009D4A81(float y, float x);   // 0x0046B4F0

#pragma code_seg(".text$009D4A81")
int32_t cGZWinItems::HitTest(int32_t x, int32_t z)
{
	int32_t count = Items().size();
	if (count == 0)
		return -1;
	int32_t dx = i138 - i128 + x;
	int32_t dy = i13C - i12C + z;
	f160 = sqrt((float)(dx * dx + dy * dy));   // (the float overload, as the call of atan2 below)
	if (f160 < 1.0f)
		return -1;
	float angle = Atan2X_009D4A81((float)dx, (float)-dy);
	f164 = angle;
	for (int32_t i = 0; i < count; i++)
	{
		cItemI &item = Items()[i];
		if (item.enabled && x >= item.f20 && x < item.f20 + item.f28 && z >= item.f24 && z < item.f24 + item.f2C)
			return i;
	}
	if ((float)i15C >= f160)
	{
		f164 = 0.0f;
		return -1;
	}
	if (i170 != 0 && (float)(uint32_t)i170 < f160)
		return -1;
	float segments = (float)i154;
	float v = (angle - i158 * 0.7853982f) * (segments * 0.15915494f) + 0.5;
	while (v >= i154)
		v -= i154;
	while (v < 0.0)
		v += i154;
	int32_t idx = (int32_t)v;
	if (idx >= count)
		idx = -1;
	if (idx != -1 && !Items()[idx].enabled)
		idx = -1;
	return idx;
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
