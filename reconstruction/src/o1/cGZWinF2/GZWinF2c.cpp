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

cIGZPoolServiceF *GetPoolF();

namespace _STL {
template <class T>
class cPoolAllocF
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cPoolAllocF<U> other; };
	cPoolAllocF() {}
	template <class U> cPoolAllocF(const cPoolAllocF<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void * = 0) { return (T *)GetPoolF()->Alloc(n * sizeof(T)); }
	void deallocate(pointer p, size_type) { GetPoolF()->Free(p); }
	size_type max_size() const { return size_type(-1) / sizeof(T); }
	void construct(pointer p, const T &v) { new (p) T(v); }
	void destroy(pointer p) { p->~T(); }
};
template <class T, class U> bool operator==(const cPoolAllocF<T> &, const cPoolAllocF<U> &) { return true; }
template <class T, class U> bool operator!=(const cPoolAllocF<T> &, const cPoolAllocF<U> &) { return false; }
}

typedef std::list<int32_t, _STL::cPoolAllocF<int32_t> > ChildIdList;

// (the caller-side record SetItemInfo and GetItemInfo exchange)
struct cItemInfoF2
{
	cItemInfoF2();    // 0x009D3123
	~cItemInfoF2();   // 0x009D318C
	cIGZString *text;       // +0
	int32_t f04;
	int32_t f08, f0C, f10, f14;
	cIGZObjF2 *obj;         // +0x18
	int32_t f1C, f20, f24, f28;
	bool b2C, b2D, b2E, b2F;
	ChildIdList childIds;   // +0x30
};

// (what slot 25 takes: a position pair, then the item record)
struct cAddArgF2
{
	int32_t a, b;
	cItemInfoF2 info;
};

class __declspec(novtable) cIGZWinF2 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void SetFlagF(uint32_t mask, bool on) = 0;   // slot 3
	virtual bool GetFlagF(uint32_t mask) = 0;
	virtual void SetPair138(int32_t a, int32_t b) = 0;
	virtual void GetPair138(int32_t *a, int32_t *b) = 0;
	virtual void SetInt134(int32_t v) = 0;
	virtual void S8() = 0;
	virtual void SetPair16C(int32_t a, int32_t b) = 0;
	virtual void GetPair16C(int32_t *a, int32_t *b) = 0;
	virtual void SetInt128(int32_t v) = 0;
	virtual void S12() = 0;
	virtual void SetInt130(uint32_t v) = 0;
	virtual uint32_t GetInt130() = 0;
	virtual void SetInt124(uint32_t v) = 0;
	virtual uint32_t GetColor124() = 0;
	virtual void SetInt180(int32_t v) = 0;
	virtual int32_t GetInt180() = 0;
	virtual bool SetSlotObj(int32_t index, cIGZSizedF2 *obj, const cRZRect *rect) = 0;   // slot 19
	virtual int32_t AddSlotObj(cIGZSizedF2 *obj, const cRZRect *rect) = 0;   // slot 20
	virtual bool GetRecord(uint32_t idx, int32_t *a, cRZRect *r) = 0;   // slot 21
	virtual void ClearExtraObjs() = 0;   // slot 22
	virtual int32_t AddItemFull(int32_t a, int32_t b, const cIGZString &text, int32_t f04, int32_t f0C, int32_t f10, int32_t f14) = 0;   // slot 23
	virtual int32_t AddItemText(int32_t a, int32_t b, const cIGZString &text, int32_t f04) = 0;   // slot 24
	virtual int32_t AddItemRaw(cAddArgF2 *arg) = 0;   // slot 25
	virtual void Reparent(int32_t id, int32_t newParent, int32_t pos) = 0;   // slot 26
	virtual bool RemoveItem(int32_t id) = 0;   // slot 27
	virtual void PullBack() = 0;
	virtual bool GetItemInfo(int32_t id, cItemInfoF2 *info) = 0;   // slot 29
	virtual bool SetItemInfo(int32_t id, const cItemInfoF2 *info) = 0;   // slot 30
	virtual cIGZString *GetItemText(int32_t id) = 0;   // slot 31
	virtual bool SetItemText(int32_t id, const cIGZString &v) = 0;
	virtual int32_t GetItemInt1C(int32_t id) = 0;
	virtual bool SetItemInt1C(int32_t id, int32_t value) = 0;
	virtual int32_t GetItemField(int32_t id, int32_t which) = 0;
	virtual bool SetItemField(int32_t id, int32_t which, int32_t v) = 0;   // slot 36
	virtual void SetObj(cIGZObjF2 *obj) = 0;
	virtual cIGZObjF2 *GetItemObj(int32_t id) = 0;
	virtual bool SetItemObj(int32_t id, cIGZObjF2 *o) = 0;   // slot 39
	virtual int32_t GetArr(int32_t index) = 0;
	virtual void SetArr(int32_t index, int32_t value) = 0;
	virtual int32_t GetItemField2(int32_t id, int32_t which) = 0;
	virtual bool SetItemField2(int32_t id, int32_t which, int32_t v) = 0;   // slot 43
	virtual bool GetItemFlag44(int32_t id) = 0;
	virtual bool SetItemFlag44(int32_t id, bool v) = 0;
	virtual bool Slot46(int32_t id) = 0;
	virtual bool Slot47(int32_t id) = 0;
	virtual int32_t GetItemInt88(int32_t id) = 0;
	virtual bool GetChildIds(int32_t id, int32_t *out) = 0;   // slot 49
	virtual bool GetItemFlag46(int32_t id) = 0;
	virtual int32_t GetItemFirstChild(int32_t id) = 0;
	virtual int32_t GetItemInt4(int32_t id) = 0;
	virtual int32_t GetCount() = 0;
	virtual int32_t GetFirstId() = 0;
	virtual bool GetItemIds(int32_t *out) = 0;
	virtual bool Select(int32_t id, bool force) = 0;   // slot 56
	virtual bool Deselect(int32_t id) = 0;
	virtual bool ClearFlags46() = 0;
	virtual cGZWin *GetGZWin() = 0;   // slot 59 (0x009CFA36)
};

class cGZWinF2 : public cIGZWinF2, public cGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetFlagF(uint32_t mask, bool on);
	virtual bool GetFlagF(uint32_t mask);
	virtual void SetPair138(int32_t a, int32_t b);
	virtual void GetPair138(int32_t *a, int32_t *b);
	virtual void SetInt134(int32_t v);
	virtual void S8();
	virtual void SetPair16C(int32_t a, int32_t b);
	virtual void GetPair16C(int32_t *a, int32_t *b);
	virtual void SetInt128(int32_t v);
	virtual void S12();
	virtual void SetInt130(uint32_t v);
	virtual uint32_t GetInt130();
	virtual void SetInt124(uint32_t v);
	virtual uint32_t GetColor124();
	virtual void SetInt180(int32_t v);
	virtual int32_t GetInt180();
	virtual bool SetSlotObj(int32_t index, cIGZSizedF2 *obj, const cRZRect *rect);
	virtual int32_t AddSlotObj(cIGZSizedF2 *obj, const cRZRect *rect);
	virtual bool GetRecord(uint32_t idx, int32_t *a, cRZRect *r);
	virtual void ClearExtraObjs();
	virtual int32_t AddItemFull(int32_t a, int32_t b, const cIGZString &text, int32_t f04, int32_t f0C, int32_t f10, int32_t f14);
	virtual int32_t AddItemText(int32_t a, int32_t b, const cIGZString &text, int32_t f04);
	virtual int32_t AddItemRaw(cAddArgF2 *arg);   // 0x009D3A7A
	virtual void Reparent(int32_t id, int32_t newParent, int32_t pos);
	virtual bool RemoveItem(int32_t id);
	virtual void PullBack();
	virtual bool GetItemInfo(int32_t id, cItemInfoF2 *info);
	virtual bool SetItemInfo(int32_t id, const cItemInfoF2 *info);
	virtual cIGZString *GetItemText(int32_t id);
	virtual bool SetItemText(int32_t id, const cIGZString &v);
	virtual int32_t GetItemInt1C(int32_t id);
	virtual bool SetItemInt1C(int32_t id, int32_t value);
	virtual int32_t GetItemField(int32_t id, int32_t which);
	virtual bool SetItemField(int32_t id, int32_t which, int32_t v);
	virtual void SetObj(cIGZObjF2 *obj);
	virtual cIGZObjF2 *GetItemObj(int32_t id);
	virtual bool SetItemObj(int32_t id, cIGZObjF2 *o);
	virtual int32_t GetArr(int32_t index);
	virtual void SetArr(int32_t index, int32_t value);
	virtual int32_t GetItemField2(int32_t id, int32_t which);
	virtual bool SetItemField2(int32_t id, int32_t which, int32_t v);
	virtual bool GetItemFlag44(int32_t id);
	virtual bool SetItemFlag44(int32_t id, bool v);
	virtual bool Slot46(int32_t id);
	virtual bool Slot47(int32_t id);
	virtual int32_t GetItemInt88(int32_t id);
	virtual bool GetChildIds(int32_t id, int32_t *out);
	virtual bool GetItemFlag46(int32_t id);
	virtual int32_t GetItemFirstChild(int32_t id);
	virtual int32_t GetItemInt4(int32_t id);
	virtual int32_t GetCount();
	virtual int32_t GetFirstId();
	virtual bool GetItemIds(int32_t *out);
	virtual bool Select(int32_t id, bool force);
	virtual bool Deselect(int32_t id);
	virtual bool ClearFlags46();
	virtual cGZWin *GetGZWin();

	// overrides of cGZWin virtuals the class declares itself
	virtual bool DoMessage(cGZMessage &msg);   // 0x009CFD0B
	virtual bool Shutdown();   // 0x009D320F
	virtual bool GZPaint();   // 0x009D37C6
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009D14BF
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009CFF04
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009D1031
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);   // 0x009D135A
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // 0x009D2577
	virtual bool Init();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta);

	cItemF2 *FindItem(int32_t id);   // 0x009D1EE1
	void Layout354F();   // 0x009D354F
	cItemF2 *ItemAtPoint(int32_t x, int32_t y);   // 0x009D0626
	void SetDrop(std::vector<cItemF2 *> *src, int32_t x, int32_t y);   // 0x009D067F
	void ClearFlag46Rec(cItemF2 *item, bool a, bool b);   // 0x009D0F85
	void PruneSelection();   // 0x009D0FD1
	void CreateSbA();   // 0x009D0112
	void CreateSbB();   // 0x009D01C0
	void DestroySbA();  // 0x009CFC7E
	void DestroySbB();  // 0x009CFCB3
	void PlaceBars();   // 0x009D026E
	void UpdateBars();  // 0x009D0331
	void SyncBars();    // 0x009D049B
	void EnsureRoot();   // 0x009D3312
	void Layout3956();   // 0x009D3956
	void Setup0888();   // 0x009D0888
	void UnlinkItem(cItemF2 *item);   // 0x009D1735
	void LayoutItem(cItemF2 *item, uint32_t *count, int32_t depth, uint32_t *maxWidth);   // 0x009D2FD6
	void DrawItem(cItemF2 *item, uint32_t *count, int32_t depth, std::vector<bool> *bits, int32_t flag);   // 0x009D17A8

	cGZWinF2();   // 0x009D2BD1... (ctor 0x009D2BF0)
	virtual ~cGZWinF2();   // 0x009D2D91 (body)

protected:
	uint32_t f0DC;                  // +0xDC
	std::map<int32_t, cItemF2 *> items;   // +0xE0
	std::vector<int32_t> vecEC;     // +0xEC
	std::vector<cItemF2 *> vecF8;   // +0xF8
	std::vector<cItemF2 *> vec;     // +0x104
	cItemF2 *root;                  // +0x110
	cIGZObjF2 *defObj;              // +0x114
	uint32_t count;                 // +0x118
	bool flag11C;                   // +0x11C
	bool dirty;                     // +0x11D
	bool b11E, b11F, b120, b121;
	uint8_t pad122[2];
	uint32_t int124;                // +0x124
	uint32_t int128;                // +0x128
	uint32_t int12C;                // +0x12C
	uint32_t int130;                // +0x130
	int32_t int134;                 // +0x134
	int32_t pair138a, pair138b;     // +0x138
	uint32_t f140, f144;
	uint32_t flags;                 // +0x148
	cIGZBuffer *surf;           // +0x14C
	cIGZWinScrollbarX *sbA, *sbB;   // +0x150, +0x154
	uint32_t pos158, pad15C;
	uint32_t limit160, pad164, base168;
	int32_t pair16Ca, pair16Cb;     // +0x16C
	uint32_t f174, f178, f17C;
	int32_t int180;                 // +0x180
	cRZRect rect184;                // +0x184
	cRZRect rect194;                // +0x194
	cLIText emptyText;              // +0x1A4
	std::vector<cRecF2> recs;       // +0x1B8
};

// (the service at 0x00913C72 under a name of its own: slot 17 creates a window by class id)
class cIGZWinFactoryF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbarX *CreateWin(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF *RZGetWinFactoryF();   // 0x00913C72

// ---- the grid window's surface (slots as used by the paint code)
template <int K, int N> struct FIdx {};
template <class B, int K, int N> struct FPad : FPad<B, K, N - 1> { virtual void fp(FIdx<K, N>) = 0; };
template <class B, int K> struct FPad<B, K, 0> : B {};
struct cF2Pad0 : cIGZUnknown {};
struct cF2SurfA : FPad<cF2Pad0, 1, 3> { virtual bool Lock(uint32_t f) = 0; virtual void Unlock(uint32_t f) = 0; };
struct cF2SurfB : FPad<cF2SurfA, 2, 4> { virtual const cRZRect *GetRect() = 0; };
struct cF2SurfC : FPad<cF2SurfB, 3, 7> { virtual void FillRect(uint32_t color, const cRZRect *r, uint32_t f) = 0; };
typedef cF2SurfC cF2Surf;

#pragma code_seg(".text$009D37C6")
bool cGZWinF2::GZPaint()
{
	if (dirty)
		Layout354F();
	if (GetFlagF(0x20))
	{
		member6C->SetColor(int124);
		member6C->Fill(rect24);
	}
	if (limit160 > 0)
	{
		if (b11E)
		{
			PruneSelection();
			b11E = false;
		}
		if (GetFlagF(0x20))
		{
			if (((cF2Surf *)surf)->Lock(0x8001))
			{
				const cRZRect *r = ((cF2Surf *)surf)->GetRect();
				cRZRect lr;
				lr.left = r->left;
				lr.top = r->top;
				lr.right = r->right;
				lr.bottom = r->bottom;
				((cF2Surf *)surf)->FillRect(int124, &lr, 0);
				((cF2Surf *)surf)->Unlock(0x8001);
			}
		}
		uint32_t count = 0;
		std::vector<bool> bits;
		DrawItem(root, &count, 0, &bits, 0);
		cRZRect rr = rect184;
		rr.Offset(f140, 0);
		member6C->Blt(surf, rr, rect194);
	}
	return true;
}

#pragma code_seg(".text$009D2485")
bool cGZWinF2::GetChildIds(int32_t id, int32_t *out)
{
	if (out)
	{
		cItemF2 *item = FindItem(id);
		if (item)
		{
			std::list<cItemF2 *> &k = item->kids;
			std::list<cItemF2 *>::iterator end = k.end();
			std::list<cItemF2 *>::iterator it = k.begin();
			if (it != end)
			{
				int32_t *p = out;
				do
				{
					*p = (*it)->id;
					++it;
					p++;
				} while (it != end);
			}
			return true;
		}
	}
	return false;
}


#pragma code_seg(".text$009D3E03")
bool cGZWinF2::Slot46(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		if (dirty)
			Layout354F();
		if (item->b47)
		{
			uint32_t pos = item->f7C;
			if (pos >= pos158 && pos < base168 + pos158)
				return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009D407E")
void cGZWinF2::ClearExtraObjs()
{
	std::vector<cRecF2> &v = recs;
	uint32_t n = v.size();
	if (n > 4)
	{
		for (uint32_t i = 4; i < n; i++)
			if (v[i].obj)
				v[i].obj->Release();
		v.resize(4);
	}
}
#pragma code_seg()
