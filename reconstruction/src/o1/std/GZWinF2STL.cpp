// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <math.h>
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

class cIGZSliderImage;
class cIGZWinSlider;
class cIGZWinScrollbarX : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
	virtual cIGZWinSlider *AsIGZWinSlider() = 0;
	virtual bool SetValue(int32_t value) = 0;
	virtual int32_t GetValue() = 0;
	virtual bool SetMinMax(int32_t min, int32_t max) = 0;
	virtual bool GetMinMax(int32_t *min, int32_t *max) = 0;
	virtual bool SetOrientation(int32_t o) = 0;
	virtual int32_t GetOrientation() = 0;
	virtual bool SetPageSize(int32_t size) = 0;
	virtual uint32_t GetPageSize() = 0;
	virtual bool SetLineSize(int32_t size) = 0;
	virtual uint32_t GetLineSize() = 0;
	virtual void SetLineAndPageCount(uint32_t lines, uint32_t pages) = 0;
	virtual void GetLineAndPageCount(uint32_t *lines, uint32_t *pages) = 0;
	virtual bool SetImageX(cIGZSliderImage *image, const cRZRect *area) = 0;
	virtual bool GetImageX(cRZRect *area, cIGZSliderImage **image, int32_t *extra) = 0;
	virtual bool GetMinMaxInfo(cRZRect *rect) = 0;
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

// ---- f31: the grid/list/tree window cGZWinF (name inferred), second pass.
// cIGZWinF2 at +0 (vtable 0xAE3240, 60 slots), cGZWin at +4.
class cIGZObjF2 : public cIGZUnknown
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
	virtual uint32_t Measure(uint32_t a, uint32_t b) = 0;   // slot 37
	virtual void Unused38() = 0; virtual void Unused39() = 0; virtual void Unused40() = 0;
	virtual void Unused41() = 0; virtual void Unused42() = 0; virtual void Unused43() = 0;
	virtual void Unused44() = 0; virtual void Unused45() = 0; virtual void Unused46() = 0;
	virtual void Unused47() = 0;
	virtual uint32_t MeasureText(const char *text, uint32_t length) = 0;   // slot 48
};

// (a GZ string whose constructor is the game's own, 0x00578390)
class cLIText : public cRZString
{
public:
	cLIText();             // 0x00578390
	virtual ~cLIText();    // 0x00414250
};

class cIGZScrollF2 : public cIGZUnknown
{
public:
	virtual void S3() = 0; virtual void S4() = 0;
	virtual void SetPos(uint32_t pos) = 0;   // slot 5
};

// (a sized object the window lays out: width and height slots 9 and 10)
class cIGZSizedF2 : public cIGZUnknown
{
public:
	virtual void T3() = 0; virtual void T4() = 0; virtual void T5() = 0;
	virtual void T6() = 0; virtual void T7() = 0; virtual void T8() = 0;
	virtual uint32_t GetWidth() = 0;    // slot 9
	virtual uint32_t GetHeight() = 0;   // slot 10
};

struct cItemF2
{
	cItemF2();    // 0x009D2B42
	~cItemF2();   // 0x009D2BD9
	int32_t id;                  // +0
	int32_t f04;
	cLIText text;                // +8
	int32_t f1C;
	cIGZObjF2 *obj;              // +0x20
	int32_t f24, f28, f2C, f30;
	int32_t f34, f38, f3C, f40;
	bool b44, b45, b46, b47, b48, b49, b4A, b4B;
	int32_t f4C, f50, f54, f58;
	cRZRect r5C;                 // +0x5C
	cRZRect r6C;                 // +0x6C
	int32_t f7C;
	cItemF2 *parent;             // +0x80
	std::list<cItemF2 *> kids;   // +0x84
	int32_t kidCount;            // +0x88
};

struct cRecF2
{
	cIGZSizedF2 *obj;
	cRZRect rect;
};

// ---- the pool service and the list allocator over it (childIds)
class cIGZPoolServiceF : public cIGZUnknown
{
public:
	virtual void *Alloc(uint32_t size) = 0;
	virtual void Free(void *p) = 0;
};

class cPoolPtrF
{
public:
	cPoolPtrF();    // 0x00411840
	~cPoolPtrF();   // 0x00411870
	cIGZPoolServiceF *srv;
};

extern cIGZPoolServiceF *g_poolF;   // 0x00BAC09C

// ---- explicit instantiations of the containers cGZWinF2 uses; hints below
template class std::vector<cRecF2>;
template class std::vector<cItemF2 *>;
template class std::list<cItemF2 *>;
template class std::map<int32_t, cItemF2 *>;
template cItemF2 **std::find<cItemF2 **, cItemF2 *>(cItemF2 **, cItemF2 **, cItemF2 *const &);
// @place 009D0804 ??$uninitialized_fill_n@PAUcRecF2@@IU1@@_STL@@YAPAUcRecF2@@PAU1@IABU1@@Z
// @place 009D003A ??$__copy_backward@PAUcRecF2@@PAU1@H@_STL@@YAPAUcRecF2@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009D0008 ??$__copy@PAUcRecF2@@PAU1@H@_STL@@YAPAUcRecF2@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009D0008 ??$__copy@PBUcRecF2@@PAU1@H@_STL@@YAPAUcRecF2@@PBU1@0PAU1@ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009D0804 ??$find@PAPAUcItemF2@@PAU1@@_STL@@YAPAPAUcItemF2@@PAPAU1@0ABQAU1@@Z
// @place 009D07E7 ??$__copy_backward_ptrs@PAUcRecF2@@PAU1@@_STL@@YAPAUcRecF2@@PAU1@00ABU__false_type@0@@Z
// @place 009D07CA ??$__copy_ptrs@PAUcRecF2@@PAU1@@_STL@@YAPAUcRecF2@@PAU1@00ABU__false_type@0@@Z
// @place 009D07CA ??$__copy_ptrs@PBUcRecF2@@PAU1@@_STL@@YAPAUcRecF2@@PBU1@0PAU1@ABU__false_type@0@@Z
// @place 009D1E59 ?_M_insert@?$_Rb_tree@HU?$pair@$$CBHPAUcItemF2@@@_STL@@U?$_Select1st@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHPAUcItemF2@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHPAUcItemF2@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBHPAUcItemF2@@@2@0@Z
// @place 009D1F65 ?erase@?$vector@UcRecF2@@V?$allocator@UcRecF2@@@_STL@@@_STL@@QAEPAUcRecF2@@PAU3@0@Z
// @place 009D2992 ?_M_insert_overflow@?$vector@UcRecF2@@V?$allocator@UcRecF2@@@_STL@@@_STL@@IAEXPAUcRecF2@@ABU3@ABU__false_type@2@I_N@Z
// @place 009D2A50 ?_M_fill_insert@?$vector@UcRecF2@@V?$allocator@UcRecF2@@@_STL@@@_STL@@QAEXPAUcRecF2@@IABU3@@Z
