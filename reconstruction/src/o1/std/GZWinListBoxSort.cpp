// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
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

class cIGZWinNotify;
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

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

// ---- cGZWinListBox (name from the registry: "IGZWinListBox" = iid 0x4132242B,
// class 0x00000598; constructor 0x009CA883): cGZWin first, the 66-slot
// interface at +0xD8, and 18 further virtuals of its own after the cGZWin ones.
class cIGZLineFont : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0; virtual void Unused29() = 0;
	virtual void Unused30() = 0; virtual void Unused31() = 0; virtual void Unused32() = 0;
	virtual void Unused33() = 0; virtual void Unused34() = 0; virtual void Unused35() = 0;
	virtual void Unused36() = 0;
	virtual int32_t CharHeight(void *buffer, uint32_t length) = 0;   // slot 37
	virtual void Unused38() = 0; virtual void Unused39() = 0; virtual void Unused40() = 0;
	virtual void Unused41() = 0;
	virtual int32_t Measure(const char *text, uint32_t length, int32_t a, int32_t b) = 0;   // slot 42
	virtual void Unused43() = 0; virtual void Unused44() = 0; virtual void Unused45() = 0;
	virtual void Unused46() = 0; virtual void Unused47() = 0;
	virtual int32_t Width(const char *text, uint32_t length) = 0;   // slot 48
	virtual uint32_t Width49(const char *text, uint32_t len, uint32_t *outLen) = 0;   /* slot 49 */ virtual void Unused50() = 0;
	virtual void DrawText(void *buffer, int32_t x, int32_t y, const char *text, uint32_t length, uint32_t color, uint32_t flags, uint32_t a, uint32_t b) = 0;   // slot 51
};

class cIGZLineInputService : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04();
	virtual cIGZLineFont *GetFont(uint32_t id);   // slot 5
	virtual void U06(); 	virtual void U07(); 
	virtual void U08(); 	virtual void U09(); 	virtual void U10(); 	virtual void U11(); 
	virtual void U12(); 	virtual void U13(); 	virtual void U14(); 	virtual void U15(); 
	virtual void U16(); 	virtual void U17(); 	virtual void U18(); 	virtual void U19(); 
	virtual void U20(); 	virtual void U21(); 	virtual void U22(); 	virtual void U23(); 
	virtual void U24(); 	virtual void U25(); 	virtual void U26(); 	virtual void U27(); 
	virtual void U28(); 	virtual void U29(); 	virtual void U30(); 	virtual void U31(); 

	virtual uint32_t GetColorValue(uint32_t id);   // slot 32
};
cIGZLineInputService *RZGetLineInputService();   // 0x00913C72
int32_t RZGetEncoding();   // 0x00940DA8

struct cLBItem : public cRZString
{
	uint32_t value;   // +0x14
	cLBItem() {}
	cLBItem(const cLBItem &o);   // 0x009CA065
	cLBItem(const cIGZString &s) : cRZString(s) {}
	cLBItem &operator=(const cLBItem &o);   // 0x009CA734
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
};

struct cLBItem;
class cIGZLBFilter : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09();
	virtual bool Test(const cLBItem *item, bool flag);   // slot 10
};

struct cLBNode
{
	cLBNode *next;
	cLBNode *prev;
	cLBItem item;
};

class cIGZSliderImage : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11();
	virtual const cRZRect *GetRectPtr();   // slot 12
};

class cIGZLBSB : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // 3
	virtual void U04();
	virtual bool SetValue(int32_t value);   // 5
	virtual void U06();
	virtual bool SetMinMax(int32_t min, int32_t max);   // 7
	virtual void U08(); virtual void U09(); virtual void U10(); virtual void U11();
	virtual void U12(); virtual void U13(); virtual void U14();
	virtual void SetLineAndPageCount(uint32_t lines, uint32_t pages);   // 15
	virtual void U16();
	virtual bool SetImageX(const cRZRect *area, cIGZSliderImage *image, int32_t unused);   // 17
};

class cIGZWinNotify : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08();
	virtual void Notify(uint32_t code, cIGZWin *win, uint32_t arg);   // slot 9
};

class cIGZAsWinObj : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // slot 3
};

class cIGZLBMeasureA : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09();
	virtual int32_t Measure();   // slot 10
};

class cIGZLBMeasureB : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06();
	virtual void U07(); virtual void U08(); virtual void U09(); virtual void U10();
	virtual void U11(); virtual void U12(); virtual void U13(); virtual void U14();
	virtual void U15(); virtual void U16(); virtual void U17(); virtual void U18();
	virtual void U19(); virtual void U20(); virtual void U21(); virtual void U22();
	virtual void U23(); virtual void U24(); virtual void U25(); virtual void U26();
	virtual void U27(); virtual void U28(); virtual void U29(); virtual void U30();
	virtual void U31(); virtual void U32(); virtual void U33(); virtual void U34();
	virtual int32_t Measure();   // slot 35
};

#define LB_MAX(a, b) ((a) > (b) ? (a) : (b))

struct cSpinTimer
{
	uint8_t data[0x18];
	cSpinTimer(int32_t n);   // 0x0088FEDF
	~cSpinTimer();           // 0x00A6D837
	uint32_t Elapsed();      // 0x00890198 (name inferred)
	void Start();            // 0x0089058F
};

struct cLBMember
{
	cLBMember(bool *arg);    // 0x009C9DDB
	~cLBMember();            // 0x009D7712
	uint32_t data;
};

class cIGZWinListBox : public cIGZUnknown
{
public:
	virtual cIGZWin * AsIGZWin() = 0;   // 3
	virtual bool Slot04(int32_t arg) = 0;   // 4
	virtual bool Slot05(const cIGZString &s) = 0;   // 5
	virtual void Slot06() = 0;   // 6
	virtual bool Slot07(const cIGZString *s, int32_t pos, uint32_t value) = 0;   // 7
	virtual bool Slot08(const cIGZString *s, int32_t b) = 0;   // 8
	virtual bool Slot09() = 0;   // 9
	virtual bool SelectItem(int32_t index, bool notify) = 0;   // 10
	virtual bool Slot11(int32_t value, bool notify) = 0;   // 11
	virtual uint32_t Slot12() = 0;   // 12
	virtual uint32_t Slot13() = 0;   // 13
	virtual void Slot14() = 0;   // 14
	virtual bool Slot15() = 0;   // 15
	virtual bool Slot16() = 0;   // 16
	virtual void SetByte37(bool v) = 0;   // 17
	virtual bool GetByte37() = 0;   // 18
	virtual void Slot19(cRZRect *r) = 0;   // 19
	virtual bool SelectPrev() = 0;   // 20
	virtual bool SelectNext() = 0;   // 21
	virtual bool ScrollToTop() = 0;   // 22
	virtual bool ScrollToBottom() = 0;   // 23
	virtual bool PageUp() = 0;   // 24
	virtual bool PageDown() = 0;   // 25
	virtual bool IsIndexVisible(int32_t index) = 0;   // 26
	virtual void ScrollIntoView(int32_t index) = 0;   // 27
	virtual bool Slot28(char c) = 0;   // 28
	virtual void SetTop(int32_t v) = 0;   // 29
	virtual int32_t GetCount() = 0;   // 30
	virtual bool Slot31() = 0;   // 31
	virtual bool Slot32() = 0;   // 32
	virtual int32_t Slot33() = 0;   // 33
	virtual int32_t Slot34(int32_t x, int32_t y, bool clamp) = 0;   // 34
	virtual bool SetBytes58(uint8_t a, uint8_t b) = 0;   // 35
	virtual bool GetBytes58(uint8_t *a, uint8_t *b) = 0;   // 36
	virtual void SetObj40(cIGZUnknown *obj) = 0;   // 37
	virtual void SetObj10(cIGZUnknown *obj) = 0;   // 38
	virtual bool SetColorIdx(int32_t index, uint32_t color) = 0;   // 39
	virtual bool GetColorIdx(int32_t index, uint32_t *color) = 0;   // 40
	virtual bool ClearColorIdx(int32_t index) = 0;   // 41
	virtual void SetColorC(uint32_t color) = 0;   // 42
	virtual bool GetColorC(uint32_t *color) = 0;   // 43
	virtual void SetByte5A(bool v) = 0;   // 44
	virtual bool GetByte5A() = 0;   // 45
	virtual void SetAlpha(float value) = 0;   // 46
	virtual bool Slot47() = 0;   // 47
	virtual bool Slot48() = 0;   // 48
	virtual bool Slot49(int32_t idx, cIGZString *out) = 0;   // 49
	virtual bool Slot50(int32_t *out, cIGZLBFilter *f) = 0;   // 50
	virtual void SetFlag35(bool v) = 0;   // 51
	virtual bool GetFlag35() = 0;   // 52
	virtual void SetFlag36(bool v) = 0;   // 53
	virtual bool GetFlag36() = 0;   // 54
	virtual void SetColors2(uint32_t a, uint32_t b) = 0;   // 55
	virtual bool GetColors2(uint32_t *a, uint32_t *b) = 0;   // 56
	virtual bool SetBytes54(uint8_t a, uint8_t b) = 0;   // 57
	virtual bool GetBytes54(uint8_t *a, uint8_t *b) = 0;   // 58
	virtual bool SetBytes56(uint8_t a, uint8_t b) = 0;   // 59
	virtual bool GetBytes56(uint8_t *a, uint8_t *b) = 0;   // 60
	virtual bool SetByte30(uint8_t v) = 0;   // 61
	virtual bool Slot62(cIGZSliderImage *img, const cRZRect *rect) = 0;   // 62
	virtual bool Slot63() = 0;   // 63
	virtual bool SetFlag160(bool v) = 0;   // 64
	virtual bool GetFlag160() = 0;   // 65
};

class cGZWinListBox : public cGZWin, public cIGZWinListBox
{
public:
	cGZWinListBox(bool flag);   // 0x009CA883
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinListBox();
	virtual cIGZWin * AsIGZWin();
	virtual bool Slot04(int32_t arg);
	virtual bool Slot05(const cIGZString &s);
	virtual void Slot06();
	virtual bool Slot07(const cIGZString *s, int32_t pos, uint32_t value);
	virtual bool Slot08(const cIGZString *s, int32_t b);
	virtual bool Slot09();
	virtual bool SelectItem(int32_t index, bool notify);
	virtual bool Slot11(int32_t value, bool notify);
	virtual uint32_t Slot12();
	virtual uint32_t Slot13();
	virtual void Slot14();
	virtual bool Slot15();
	virtual bool Slot16();
	virtual void SetByte37(bool v);
	virtual bool GetByte37();
	virtual void Slot19(cRZRect *r);
	virtual bool SelectPrev();
	virtual bool SelectNext();
	virtual bool ScrollToTop();
	virtual bool ScrollToBottom();
	virtual bool PageUp();
	virtual bool PageDown();
	virtual bool IsIndexVisible(int32_t index);
	virtual void ScrollIntoView(int32_t index);
	virtual bool Slot28(char c);
	virtual void SetTop(int32_t v);
	virtual int32_t GetCount();
	virtual bool Slot31();
	virtual bool Slot32();
	virtual int32_t Slot33();
	virtual int32_t Slot34(int32_t x, int32_t y, bool clamp);
	virtual bool SetBytes58(uint8_t a, uint8_t b);
	virtual bool GetBytes58(uint8_t *a, uint8_t *b);
	virtual void SetObj40(cIGZUnknown *obj);
	virtual void SetObj10(cIGZUnknown *obj);
	virtual bool SetColorIdx(int32_t index, uint32_t color);
	virtual bool GetColorIdx(int32_t index, uint32_t *color);
	virtual bool ClearColorIdx(int32_t index);
	virtual void SetColorC(uint32_t color);
	virtual bool GetColorC(uint32_t *color);
	virtual void SetByte5A(bool v);
	virtual bool GetByte5A();
	virtual void SetAlpha(float value);
	virtual bool Slot47();
	virtual bool Slot48();
	virtual bool Slot49(int32_t idx, cIGZString *out);
	virtual bool Slot50(int32_t *out, cIGZLBFilter *f);
	virtual void SetFlag35(bool v);
	virtual bool GetFlag35();
	virtual void SetFlag36(bool v);
	virtual bool GetFlag36();
	virtual void SetColors2(uint32_t a, uint32_t b);
	virtual bool GetColors2(uint32_t *a, uint32_t *b);
	virtual bool SetBytes54(uint8_t a, uint8_t b);
	virtual bool GetBytes54(uint8_t *a, uint8_t *b);
	virtual bool SetBytes56(uint8_t a, uint8_t b);
	virtual bool GetBytes56(uint8_t *a, uint8_t *b);
	virtual bool SetByte30(uint8_t v);
	virtual bool Slot62(cIGZSliderImage *img, const cRZRect *rect);
	virtual bool Slot63();
	virtual bool SetFlag160(bool v);
	virtual bool GetFlag160();
	virtual bool Ext0(const cRZString &key);
	virtual bool Ext1(int32_t arg);
	virtual void Ext2(cIGZUnknown *obj);
	virtual bool Ext3(int32_t idx, cRZString &out);
	virtual bool Ext4(int32_t *out, const cLBItem *key);
	virtual void Ext5();
	virtual bool Ext6(int32_t idx, cLBItem **out);
	virtual bool Ext7(int32_t idx);
	virtual bool Ext8(int32_t idx, cLBItem &item);
	virtual void Ext9();
	virtual bool Ext10();
	virtual bool Ext11(bool a, bool b);
	virtual void Ext12(bool a, bool b);
	virtual bool Ext13();
	virtual bool Ext14();
	virtual bool Ext15(uint32_t x);
	virtual bool Ext16();
	virtual bool Ext17();
	cIGZAsWinObj *Child92AE();   // 0x009C92AE
	cIGZAsWinObj *Child92E1();   // 0x009C92E1

protected:
	cLBNode *list;                            // +0xDC (sentinel)
	float alpha;                               // +0xE0
	uint32_t colorC;                           // +0xE4
	cIGZUnknown *obj10;                        // +0xE8
	uint32_t colors[3];                        // +0xEC
	int32_t unkF8;                             // +0xF8
	int32_t unkFC;                             // +0xFC
	int32_t unk100;                            // +0x100
	int32_t count;                             // +0x104
	int32_t unk108;                            // +0x108
	uint8_t b10C; bool flag10D, flag10E, flag10F;   // +0x10C
	uint8_t b110, b111, pad112[2];             // +0x110
	cIGZUnknown *obj114;                       // +0x114
	cIGZUnknown *obj118;                       // +0x118
	uint8_t b11C, pad11D[3];                   // +0x11C
	int32_t unk120;                            // +0x120
	uint32_t color124;                         // +0x124
	uint32_t color128;                         // +0x128
	int8_t b12C, b12D, b12E, b12F;            // +0x12C
	uint8_t b130, b131; bool b132; uint8_t pad133;          // +0x130
	cIGZSliderImage *obj134;                     // +0x134
	cIGZUnknown *obj138;                       // +0x138
	cRZRect rect13C; uint8_t pad14C[0x10];   // +0x13C
	cSpinTimer *timer;                         // +0x15C
	bool b160; uint8_t b161, pad162[2];             // +0x160
	int32_t unk164;                            // +0x164
};

class cIObjCmp70
{
public:
	virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual int32_t Compare(const cLBItem &a, const cLBItem &b, bool cs) = 0;   // slot 22
};
class cISvc70
{
public:
	virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
	virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
	virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0;
	virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0;
	virtual void S36() = 0; virtual void S37() = 0;
	virtual cIObjCmp70 *GetObj(int32_t n) = 0;   // slot 38
};
cISvc70 *RZGetService913D7A70();   // 0x00913D7A

struct cLBCmp70
{
	cIObjCmp70 *p;
	bool operator()(const cLBItem &a, const cLBItem &b) const { return p->Compare(a, b, true) < 0; }
};

#pragma code_seg(".text$009CB16A")
bool cGZWinListBox::Slot16()
{
	cRZString buf;
	int32_t idx;
	cIObjCmp70 *cmp = RZGetService913D7A70()->GetObj(0);
	if (unkF8 >= 0)
		Ext3(unkF8, buf);
	std::list<cLBItem> &items = *reinterpret_cast<std::list<cLBItem> *>(&list);
	std::vector<cLBItem> v(unk164);
	std::copy(items.begin(), items.end(), v.begin());
	cLBCmp70 c;
	c.p = cmp;
	std::sort(v.begin(), v.end(), c);
	std::list<cLBItem>::iterator r = std::copy(v.begin(), v.end(), items.begin());
	if (unkF8 != -1)
	{

		Ext4(&idx, (const cLBItem *)&buf);
		SelectItem(idx, true);
	}
}


class cISvc913C72f70 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07();
	virtual void U08(); virtual void U09(); virtual void U10(); virtual void U11(); virtual void U12();
	virtual void U13(); virtual void U14(); virtual void U15(); virtual void U16(); virtual void U17();
	virtual void U18(); virtual void U19(); virtual void U20(); virtual void U21(); virtual void U22();
	virtual void U23(); virtual void U24(); virtual void U25(); virtual void U26(); virtual void U27();
	virtual void U28(); virtual void U29(); virtual void U30(); virtual void U31(); virtual void U32();
	virtual void U33(); virtual void U34(); virtual void U35(); virtual void U36(); virtual void U37();
	virtual void U38(); virtual void U39();
	virtual uint32_t GetThreshold();   // slot 40
};
cISvc913C72f70 *RZGetSvc913C72f70();   // 0x00913C72

#pragma code_seg(".text$009C94AD")
bool cGZWinListBox::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
    int32_t idx = Slot34(x, z, true);
    if (IsMouseCaptured())
    {
        if (!IsPointInWindowWindowCoordinates(x, z))
        {
            Ext15(-1);
            return true;
        }
        cIGZAsWinObj *child = Child92AE();
        if (child)
        {
            int32_t cx = x, cz = z;
            cIGZWin *win = child->AsIGZWin();
            WindowToWindowCoordinates(win, cx, cz);
            if (cx >= 0 && cz >= 0 && cx < win->GetW() && cz < win->GetH())
            {
                cGZMessage m;
                m.type = 7;
                m.data1 = cx;
                m.data2 = cz;
                m.data3 = flags;
                bool r = win->DoMessage(m);
                b161 = RZGetWinMgr()->GZGetCapture() == win;
                CaptureMouse();
                return r;
            }
        }
        Ext15(idx);
        return true;
    }
    CaptureMouse();
    if (!(idx >= GetCount() || idx == Slot12()))
        SelectItem(idx, true);
    if (unk120 == idx)
    {
        if (timer->Elapsed() < RZGetSvc913C72f70()->GetThreshold())
            b11C = true;
    }
    else
        unk120 = idx;
    timer->Start();
    return true;
}


template class std::vector<cLBItem>;
template class std::list<cLBItem>;
#pragma code_seg()
// @place 009C8F4C ??RcLBCmp70@@QBE_NABUcLBItem@@0@Z
// @place 009CA172 ??$__uninitialized_fill_n@PAUcLBItem@@IU1@@_STL@@YAPAUcLBItem@@PAU1@IABU1@ABU__false_type@0@@Z
// @place 009CA851 ??$__copy_backward@PAUcLBItem@@PAU1@H@_STL@@YAPAUcLBItem@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009C9314 ??$__median@UcLBItem@@UcLBCmp70@@@_STL@@YAABUcLBItem@@ABU1@00UcLBCmp70@@@Z
// @place 009C9DF6 ??0?$_Vector_base@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE@IABV?$allocator@UcLBItem@@@1@@Z
// @place 009CAB02 ??$__copy@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@PAUcLBItem@@H@_STL@@YAPAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@0PAU1@ABUinput_iterator_tag@0@PAH@Z
// @place 009CAB28 ??$__copy@PAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@H@_STL@@YA?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@PAUcLBItem@@0U10@ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009CACD6 ??$__copy_aux@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@PAUcLBItem@@@_STL@@YAPAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@0PAU1@ABU__false_type@0@@Z
// @place 009CACFC ??$__copy_aux@PAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@@_STL@@YA?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@PAUcLBItem@@0U10@ABU__false_type@0@@Z
// @place 009CA6FB ??1?$vector@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE@XZ
// @place 009CA6FB ?_M_clear@?$vector@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@IAEXXZ
// @place 009CAE62 ??$copy@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@PAUcLBItem@@@_STL@@YAPAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@0PAU1@@Z
// @place 009CAE86 ??$copy@PAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@@_STL@@YA?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@PAUcLBItem@@0U10@@Z
// @place 009CA788 ??$__unguarded_linear_insert@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@U1@UcLBCmp70@@@Z
// @place 009CA7D6 ??$__push_heap@PAUcLBItem@@HU1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@HHU1@UcLBCmp70@@@Z
// @place 009CAEF6 ??$__linear_insert@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0U1@UcLBCmp70@@@Z
// @place 009CAB5F ??$__unguarded_insertion_sort_aux@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@00UcLBCmp70@@@Z
// @place 009CAD23 ??$__unguarded_partition@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAPAUcLBItem@@PAU1@0U1@UcLBCmp70@@@Z
// @place 009CAFA2 ??$__insertion_sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CADE4 ??$__make_heap@PAUcLBItem@@UcLBCmp70@@U1@H@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@0PAH@Z
// @place 009CAE39 ??$__pop_heap_aux@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@00UcLBCmp70@@@Z
// @place 009CB03B ??$__final_insertion_sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CAEAB ??$make_heap@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CAF61 ??$sort_heap@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CAFD8 ??$__partial_sort@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@000UcLBCmp70@@@Z
// @place 009CB082 ??$partial_sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@00UcLBCmp70@@@Z
// @place 009CB09D ??$__introsort_loop@PAUcLBItem@@U1@HUcLBCmp70@@@_STL@@YAXPAUcLBItem@@00HUcLBCmp70@@@Z
// @place 009CB124 ??$sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CA01B ?erase@?$list@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@2@U32@0@Z
// @place 009C9DDB ??0?$_List_base@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE@ABV?$allocator@UcLBItem@@@1@@Z

#pragma code_seg(".text$009CA9FA")
bool cGZWinListBox::Ext16()
{
	return Ext13();
}
#pragma code_seg(".text$009CAA02")
bool cGZWinListBox::Ext17()
{
	return Ext14();
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
// merge-into: src/o1/std/GZWinListBoxSort.cpp
// merge-vas: 009C94AD
