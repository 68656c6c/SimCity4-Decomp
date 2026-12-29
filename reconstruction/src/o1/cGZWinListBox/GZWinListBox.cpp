// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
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
	virtual void Unused49() = 0; virtual void Unused50() = 0;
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
	virtual bool Slot05() = 0;   // 5
	virtual bool Slot06() = 0;   // 6
	virtual bool Slot07() = 0;   // 7
	virtual bool Slot08() = 0;   // 8
	virtual bool Slot09() = 0;   // 9
	virtual bool SelectItem(int32_t index, bool notify) = 0;   // 10
	virtual bool Slot11() = 0;   // 11
	virtual uint32_t Slot12() = 0;   // 12
	virtual bool Slot13() = 0;   // 13
	virtual void Slot14() = 0;   // 14
	virtual bool Slot15() = 0;   // 15
	virtual bool Slot16() = 0;   // 16
	virtual void SetByte37(bool v) = 0;   // 17
	virtual bool GetByte37() = 0;   // 18
	virtual bool Slot19() = 0;   // 19
	virtual bool SelectPrev() = 0;   // 20
	virtual bool SelectNext() = 0;   // 21
	virtual bool ScrollToTop() = 0;   // 22
	virtual bool ScrollToBottom() = 0;   // 23
	virtual bool PageUp() = 0;   // 24
	virtual bool PageDown() = 0;   // 25
	virtual bool IsIndexVisible(int32_t index) = 0;   // 26
	virtual void ScrollIntoView(int32_t index) = 0;   // 27
	virtual bool Slot28(int32_t arg) = 0;   // 28
	virtual void SetTop(int32_t v) = 0;   // 29
	virtual int32_t GetCount() = 0;   // 30
	virtual bool Slot31() = 0;   // 31
	virtual bool Slot32() = 0;   // 32
	virtual bool Slot33() = 0;   // 33
	virtual bool Slot34() = 0;   // 34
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
	virtual bool Slot49() = 0;   // 49
	virtual bool Slot50() = 0;   // 50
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
	virtual bool Slot62() = 0;   // 62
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
	virtual bool Slot05();
	virtual bool Slot06();
	virtual bool Slot07();
	virtual bool Slot08();
	virtual bool Slot09();
	virtual bool SelectItem(int32_t index, bool notify);
	virtual bool Slot11();
	virtual uint32_t Slot12();
	virtual bool Slot13();
	virtual void Slot14();
	virtual bool Slot15();
	virtual bool Slot16();
	virtual void SetByte37(bool v);
	virtual bool GetByte37();
	virtual bool Slot19();
	virtual bool SelectPrev();
	virtual bool SelectNext();
	virtual bool ScrollToTop();
	virtual bool ScrollToBottom();
	virtual bool PageUp();
	virtual bool PageDown();
	virtual bool IsIndexVisible(int32_t index);
	virtual void ScrollIntoView(int32_t index);
	virtual bool Slot28(int32_t arg);
	virtual void SetTop(int32_t v);
	virtual int32_t GetCount();
	virtual bool Slot31();
	virtual bool Slot32();
	virtual bool Slot33();
	virtual bool Slot34();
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
	virtual bool Slot49();
	virtual bool Slot50();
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
	virtual bool Slot62();
	virtual bool Slot63();
	virtual bool SetFlag160(bool v);
	virtual bool GetFlag160();
	virtual bool Ext0(int32_t v);
	virtual bool Ext1(int32_t arg);
	virtual bool Ext2();
	virtual bool Ext3();
	virtual bool Ext4(int32_t *out, int32_t v);
	virtual void Ext5();
	virtual bool Ext6();
	virtual bool Ext7();
	virtual bool Ext8();
	virtual void Ext9();
	virtual bool Ext10();
	virtual bool Ext11();
	virtual void Ext12(bool a, bool b);
	virtual bool Ext13();
	virtual bool Ext14();
	virtual bool Ext15();
	virtual bool Ext16();
	virtual bool Ext17();
	cIGZAsWinObj *Child92AE();   // 0x009C92AE
	cIGZAsWinObj *Child92E1();   // 0x009C92E1

protected:
	cLBMember member;                          // +0xDC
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
	uint8_t b12C, b12D, b12E; int8_t b12F;            // +0x12C
	uint8_t b130, b131; bool b132; uint8_t pad133;          // +0x130
	cIGZUnknown *obj134;                       // +0x134
	cIGZUnknown *obj138;                       // +0x138
	uint8_t pad13C[0x15C - 0x13C];             // +0x13C
	cSpinTimer *timer;                         // +0x15C
	bool b160; uint8_t b161, pad162[2];             // +0x160
	int32_t unk164;                            // +0x164
};

#pragma code_seg(".text$009C83DE")
bool cGZWinListBox::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x4132242B)
	{
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIGZWinListBox *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C85EE")
bool cGZWinListBox::Shutdown()
{
	HideWindow();
	if (obj114)
	{
		obj114->Release();
		obj114 = 0;
	}
	if (obj118)
	{
		obj118->Release();
		obj118 = 0;
	}
	if (obj10)
	{
		obj10->Release();
		obj10 = 0;
	}
	if (obj134)
	{
		obj134->Release();
		obj134 = 0;
	}
	if (obj138)
	{
		obj138->Release();
		obj138 = 0;
	}
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C8783")
void cGZWinListBox::SetFlag35(bool v)
{
	flag10D = v;
	flag10E = 0;
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C879F")
bool cGZWinListBox::GetFlag35()
{
	return flag10D;
}

#pragma code_seg(".text$009C87A3")
void cGZWinListBox::SetFlag36(bool v)
{
	flag10E = v;
	flag10D = 0;
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C87BF")
bool cGZWinListBox::GetFlag36()
{
	return flag10E;
}

#pragma code_seg(".text$009C87C3")
void cGZWinListBox::SetColors2(uint32_t a, uint32_t b)
{
	color124 = ConvertNativeToPackedRGB(a);
	color128 = ConvertNativeToPackedRGB(b);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C87FE")
bool cGZWinListBox::GetColors2(uint32_t *a, uint32_t *b)
{
	if (color124 != 0xDEADBEEF && color128 != 0xDEADBEEF)
	{
		*a = ConvertPackedRGBToNative(color124);
		*b = ConvertPackedRGBToNative(color128);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8848")
bool cGZWinListBox::SetBytes54(uint8_t a, uint8_t b)
{
	b12C = a;
	b12D = b;
	Ext5();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C8877")
bool cGZWinListBox::GetBytes54(uint8_t *a, uint8_t *b)
{
	*a = b12C;
	*b = b12D;
	return true;
}

#pragma code_seg(".text$009C888E")
bool cGZWinListBox::SetBytes56(uint8_t a, uint8_t b)
{
	b12E = a;
	b12F = b;
	Ext5();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C88BD")
bool cGZWinListBox::GetBytes56(uint8_t *a, uint8_t *b)
{
	*a = b12E;
	*b = b12F;
	return true;
}

#pragma code_seg(".text$009C88D4")
void cGZWinListBox::SetByte37(bool v)
{
	flag10F = v;
}

#pragma code_seg(".text$009C88DE")
bool cGZWinListBox::GetByte37()
{
	return flag10F;
}

#pragma code_seg(".text$009C88E2")
void cGZWinListBox::SetObj40(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (obj118)
		obj118->Release();
	obj118 = obj;
}

#pragma code_seg(".text$009C8934")
void cGZWinListBox::SetObj10(cIGZUnknown *obj)
{
	if (obj)
		obj->AddRef();
	if (obj10)
		obj10->Release();
	obj10 = obj;
	Ext5();
}

#pragma code_seg(".text$009C8969")
bool cGZWinListBox::SetColorIdx(int32_t index, uint32_t color)
{
	if (index >= 0 && index < 3)
	{
		bool same = colors[index] == color;
		colors[index] = color;
		if (same)
			InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C89A4")
bool cGZWinListBox::GetColorIdx(int32_t index, uint32_t *color)
{
	if (index >= 0 && index < 3 && colors[index] != 0xDEADBEEF)
	{
		*color = colors[index];
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C89CB")
bool cGZWinListBox::ClearColorIdx(int32_t index)
{
	return SetColorIdx(index, 0xDEADBEEF);
}

#pragma code_seg(".text$009C89DF")
void cGZWinListBox::SetColorC(uint32_t color)
{
	colorC = ConvertNativeToPackedRGB(color);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C8A09")
bool cGZWinListBox::GetColorC(uint32_t *color)
{
	if (colorC == 0xDEADBEEF)
		return false;
	*color = ConvertPackedRGBToNative(colorC);
	return true;
}

#pragma code_seg(".text$009C8A31")
void cGZWinListBox::SetByte5A(bool v)
{
	b132 = v;
}

#pragma code_seg(".text$009C8A3B")
bool cGZWinListBox::GetByte5A()
{
	return b132;
}

#pragma code_seg(".text$009C8A3F")
void cGZWinListBox::SetAlpha(float value)
{
	alpha = value;
	if (alpha > 1.0f)
		alpha = 1.0f;
	if (alpha < 0.0f)
		alpha = 0.0f;
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C8BB0")
bool cGZWinListBox::Ext1(int32_t arg)
{
	if (!IsMouseCaptured())
		Slot28(arg);
	return false;
}

#pragma code_seg(".text$009C8D71")
bool cGZWinListBox::IsIndexVisible(int32_t index)
{
	return index >= unk100 && index < unkFC + unk100;
}

#pragma code_seg(".text$009C8E29")
bool cGZWinListBox::ScrollToTop()
{
	if (GetCount() > 0)
	{
		SetTop(0);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8E46")
bool cGZWinListBox::ScrollToBottom()
{
	int32_t n = GetCount();
	if (n > 0)
	{
		if (unkFC >= n)
			SetTop(0);
		else
			SetTop(n - unkFC);
	}
	return true;
}

#pragma code_seg(".text$009C8E72")
bool cGZWinListBox::SelectPrev()
{
	if (GetCount() != 0 && unkF8 > 0 && unkF8 != -1)
	{
		SelectItem(unkF8 - 1, false);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8E9D")
bool cGZWinListBox::SelectNext()
{
	int32_t n = GetCount();
	if (n > 0 && unkF8 < n - 1)
	{
		SelectItem(unkF8 + 1, false);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C8F3C")
void cGZWinListBox::Slot14()
{
	if (!b10C)
	{
		b10C = 1;
		Slot16();
	}
}

#pragma code_seg(".text$009C8F69")
int32_t cGZWinListBox::GetCount()
{
	return unk164;
}

#pragma code_seg(".text$009C8F70")
bool cGZWinListBox::SetByte30(uint8_t v)
{
	unk108 = v;
	Ext5();
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C8666")
void cGZWinListBox::Ext5()
{
	count = unk108;
	if (obj118)
		count = LB_MAX(count, ((cIGZLBMeasureA *)obj118)->Measure());
	if (obj10)
		count = LB_MAX(count, ((cIGZLBMeasureB *)obj10)->Measure());
	if (count == 0)
		unkFC = 0;
	else
		unkFC = (GetH() - b12F * 2) / count;
}

#pragma code_seg(".text$009C8D8F")
void cGZWinListBox::ScrollIntoView(int32_t index)
{
	if (index < unk100)
		SetTop(index);
	else if (index > unk100 + unkFC - 1)
		SetTop(index - unkFC + 1);
	Ext9();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C8DD1")
void cGZWinListBox::SetTop(int32_t v)
{
	unk100 = v;
	if (GetCount() > unkFC && unk100 > GetCount() - unkFC)
		unk100 = GetCount() - unkFC;
	if (unk100 < 0)
		unk100 = 0;
	Ext9();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C912B")
bool cGZWinListBox::SetBytes58(uint8_t a, uint8_t b)
{
	b130 = a;
	b131 = b;
	return true;
}

#pragma code_seg(".text$009C913E")
bool cGZWinListBox::GetBytes58(uint8_t *a, uint8_t *b)
{
	*a = b130;
	*b = b131;
	return true;
}

#pragma code_seg(".text$009C9155")
void cGZWinListBox::Ext12(bool a, bool b)
{
	if (a)
	{
		cIGZWin *w = GetChildWindowFromID(0x4377EA2C);
		if (w)
			ChildDelete(w);
	}
	if (b)
	{
		cIGZWin *w = GetChildWindowFromID(0x4377EA2D);
		if (w)
			ChildDelete(w);
	}
}

#pragma code_seg(".text$009C919E")
bool cGZWinListBox::SetFlag160(bool v)
{
	b160 = v;
	return true;
}

#pragma code_seg(".text$009C91AD")
bool cGZWinListBox::GetFlag160()
{
	return b160;
}

#pragma code_seg(".text$009C91EE")
bool cGZWinListBox::Ext13()
{
	if (b160)
		PostMsg(notificationTarget, 3, 0x08710E0F, GetID(), Slot12());
	else
		SendMsg(notificationTarget, 3, 0x08710E0F, GetID(), Slot12());
	return true;
}

#pragma code_seg(".text$009C924E")
bool cGZWinListBox::Ext14()
{
	if (b160)
		PostMsg(notificationTarget, 3, 0x08710E10, GetID(), Slot12());
	else
		SendMsg(notificationTarget, 3, 0x08710E10, GetID(), Slot12());
	return true;
}

#pragma code_seg(".text$009C92AE")
cIGZAsWinObj *cGZWinListBox::Child92AE()
{
	cIGZAsWinObj *p = 0;
	if (GetChildAs(0x4377EA2C, 0x61325A2D, (void **)&p))
	{
		p->Release();
		return p;
	}
	return 0;
}

#pragma code_seg(".text$009C92E1")
cIGZAsWinObj *cGZWinListBox::Child92E1()
{
	cIGZAsWinObj *p = 0;
	if (GetChildAs(0x4377EA2D, 0x61325A2D, (void **)&p))
	{
		p->Release();
		return p;
	}
	return 0;
}

#pragma code_seg(".text$009C9379")
uint32_t cGZWinListBox::SetFlag(uint32_t flag, bool value)
{
	if (flag == 2)
	{
		cIGZAsWinObj *a = Child92AE();
		if (a)
			a->AsIGZWin()->SetFlag(2, value);
		cIGZAsWinObj *b = Child92E1();
		if (b)
			b->AsIGZWin()->SetFlag(2, value);
	}
	return cGZWin::SetFlag(flag, value);
}

#pragma code_seg(".text$009C8EC4")
bool cGZWinListBox::PageUp()
{
	if (GetCount() > 0)
	{
		int32_t s = unk100 - unkFC + 1;
		if (s < 0)
			s = 0;
		SetTop(s);
		SelectItem(s, false);
	}
	return true;
}

#pragma code_seg(".text$009C8EF3")
bool cGZWinListBox::PageDown()
{
	int32_t s = unk100;
	int32_t n = GetCount();
	if (n > 0)
	{
		int32_t lim = n - unkFC;
		if (unk100 < lim)
		{
			s = s + unkFC - 1;
			if (unk100 > n - unkFC)
				s = lim;
			SetTop(s);
			SelectItem(unkFC + s, false);
		}
	}
	return true;
}

#pragma code_seg(".text$009CA883")
cGZWinListBox::cGZWinListBox(bool flag)
	: member(&flag)
{
	alpha = 1.0f;
	unkF8 = -1;
	unk120 = -1;
	colorC = 0xDEADBEEF;
	obj10 = 0;
	unkFC = 0;
	unk100 = 0;
	count = 10;
	unk108 = 0;
	b10C = 0;
	flag10D = false;
	flag10E = false;
	flag10F = flag;
	b110 = 1;
	b111 = 0;
	obj114 = 0;
	obj118 = 0;
	b11C = 0;
	color124 = 0xDEADBEEF;
	color128 = 0xDEADBEEF;
	b12C = 3;
	b12D = 0;
	b12E = 3;
	b12F = 1;
	b130 = 1;
	b131 = 0;
	b132 = true;
	obj134 = 0;
	obj138 = 0;
	timer = new cSpinTimer(4);
	b160 = 0;
	b161 = 0;
	unk164 = 0;
	cGZWin::SetFillColor(RZGetLineInputService()->GetColorValue(0x28963FA8));
	for (int i = 0; i < 3; i++)
		colors[i] = 0xDEADBEEF;
	if (flag10F)
		cGZWinListBox::SetFlag35(true);
	else
		cGZWinListBox::SetFlag36(true);
}

#pragma code_seg(".text$009CAA15")
cGZWinListBox::~cGZWinListBox()
{
	delete timer;
	cGZWinListBox::Shutdown();
}

#pragma code_seg()
