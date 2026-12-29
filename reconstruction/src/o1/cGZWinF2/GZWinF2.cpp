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

// ---- f7: the grid/list window cGZWinF again (see GZWinClassF.cpp): cIGZWinF-like
// base at +0 (vtable 0xAE3240), cGZWin at +4. Only what these methods touch.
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
};

struct cItemF2
{
	cItemF2();    // 0x009D2B42
	~cItemF2();   // 0x009D2BD9
	int32_t id;                  // +0
	int32_t f04;
	cRZString text;              // +8
	int32_t f1C;
	cIGZObjF2 *obj;              // +0x20
	int32_t f24, f28, f2C, f30;
	int32_t f34, f38, f3C, f40;
	bool b44, b45, b46, b47, b48, b49, b4A, b4B;
	int32_t f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C;
	int32_t *p80;
	std::list<cItemF2 *> kids;   // +0x84
	int32_t f88;
};

struct cRecF2
{
	int32_t id;
	cRZRect rect;
};

class cGZWinF2 : public cIGZUnknown, public cGZWin
{
public:
	virtual void SetInt180(int32_t v);        // 0x009D0081
	virtual int32_t GetCount();               // 0x009D00B3
	virtual bool GetItemIds(int32_t *out);    // 0x009D00C5
	virtual int32_t GetFirstId();             // 0x009D00FA
	virtual cIGZString *GetItemText(int32_t id);                // 0x009D219B
	virtual bool SetItemText(int32_t id, const cIGZString &v);  // 0x009D21BA
	virtual bool SetItemObj(int32_t id, cIGZObjF2 *o);          // 0x009D22D4
	virtual bool GetItemFlag44(int32_t id);   // 0x009D23D9
	virtual int32_t GetItemInt88(int32_t id); // 0x009D246B
	virtual bool GetRecord(uint32_t idx, int32_t *a, cRZRect *r);   // 0x009D0C63
	virtual bool Deselect(int32_t id);   // 0x009D081F
	virtual bool SetItemField(int32_t id, int32_t which, int32_t v);    // 0x009D225F
	virtual bool SetItemField2(int32_t id, int32_t which, int32_t v);   // 0x009D237B
	virtual bool SetItemFlag44(int32_t id, bool v);   // 0x009D23F0
	virtual bool GetItemFlag46(int32_t id);           // 0x009D24C4
	virtual int32_t GetItemFirstChild(int32_t id);    // 0x009D24DB
	virtual int32_t GetItemInt4(int32_t id);          // 0x009D24FC
	virtual bool ClearFlags46();                      // 0x009D2514

	cItemF2 *FindItem(int32_t id);   // 0x009D1EE1

protected:
	uint8_t padDC[0x104 - 0xDC];
	std::vector<cItemF2 *> vec;   // +0x104
	uint8_t pad110[0x114 - 0x110];
	cIGZObjF2 *defObj;              // +0x114
	uint8_t pad118[0x11D - 0x118];
	bool dirty;                     // +0x11D
	uint8_t pad11E[0x128 - 0x11E];
	uint32_t int128;                // +0x128
	uint8_t pad12C[0x180 - 0x12C];
	int32_t int180;                 // +0x180
	uint8_t pad184[0x1A4 - 0x184];
	cRZString emptyText;            // +0x1A4
	std::vector<cRecF2> recs;       // +0x1B8
};

#pragma code_seg(".text$009D0081")
void cGZWinF2::SetInt180(int32_t v)
{
	if (int180 != v)
	{
		int180 = v;
		if (!vec.empty())
		{
			dirty = true;
			InvalidateSelfAndParents();
		}
	}
}

#pragma code_seg(".text$009D00B3")
int32_t cGZWinF2::GetCount()
{
	return vec.size();
}

#pragma code_seg(".text$009D00C5")
bool cGZWinF2::GetItemIds(int32_t *out)
{
	int32_t n = vec.size();
	for (int32_t i = 0; i < n; i++)
		out[i] = vec[i]->id;
	return true;
}

#pragma code_seg(".text$009D00FA")
int32_t cGZWinF2::GetFirstId()
{
	if (!vec.empty())
		return vec.front()->id;
	return -1;
}

#pragma code_seg(".text$009D219B")
cIGZString *cGZWinF2::GetItemText(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return &item->text;
	return &emptyText;
}

#pragma code_seg(".text$009D21BA")
bool cGZWinF2::SetItemText(int32_t id, const cIGZString &v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		item->text.operator=(v);
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D22D4")
bool cGZWinF2::SetItemObj(int32_t id, cIGZObjF2 *o)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		if (!o)
			o = defObj;
		if (item->obj != o)
		{
			item->obj = o;
			if (int128 < o->Measure(0, 0))
				int128 = item->obj->Measure(0, 0);
			dirty = true;
			InvalidateSelfAndParents();
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D23D9")
bool cGZWinF2::GetItemFlag44(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return item->b44;
	return false;
}

#pragma code_seg(".text$009D246B")
int32_t cGZWinF2::GetItemInt88(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return *(int32_t *)((uint8_t *)item + 0x88);
	return 0;
}

#pragma code_seg(".text$009D225F")
bool cGZWinF2::SetItemField(int32_t id, int32_t which, int32_t v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			item->f34 = v;
			break;
		case 1:
			item->f38 = v;
			break;
		case 2:
			item->f3C = v;
			break;
		case 3:
			item->f40 = v;
			break;
		default:
			return false;
		}
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D237B")
bool cGZWinF2::SetItemField2(int32_t id, int32_t which, int32_t v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		switch (which)
		{
		case 0:
			item->f24 = v;
			break;
		case 1:
			item->f2C = v;
			break;
		case 2:
			item->f28 = v;
			break;
		case 3:
			item->f30 = v;
			break;
		default:
			return false;
		}
		dirty = true;
		InvalidateSelfAndParents();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D23F0")
bool cGZWinF2::SetItemFlag44(int32_t id, bool v)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		if (item->b44 != v)
		{
			item->b44 = v;
			dirty = true;
			InvalidateSelfAndParents();
			if (item->b44)
				SendMsg(notificationTarget, 0x1AF5A13C, GetID(), item->id, 0);
			else
				SendMsg(notificationTarget, 0x1AF5A13D, GetID(), item->id, 0);
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$009D24C4")
bool cGZWinF2::GetItemFlag46(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return item->b46;
	return false;
}

#pragma code_seg(".text$009D24DB")
int32_t cGZWinF2::GetItemFirstChild(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item && item->p80)
		return *item->p80;
	return -1;
}

#pragma code_seg(".text$009D24FC")
int32_t cGZWinF2::GetItemInt4(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
		return *(int32_t *)((uint8_t *)item + 4);
	return -1;
}


#pragma code_seg(".text$009D2BD9")
cItemF2::~cItemF2()
{
}

#pragma code_seg(".text$009D0C63")
bool cGZWinF2::GetRecord(uint32_t idx, int32_t *a, cRZRect *r)
{
	if (idx < recs.size())
	{
		*a = recs[idx].id;
		*r = recs[idx].rect;
		return true;
	}
	return false;
}


#pragma code_seg()
