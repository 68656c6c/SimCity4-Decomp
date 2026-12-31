// cSC4ViewInputControlQuery: OnMouseMove (slot 20, +0x50) finds the occupant under the mouse, moves the highlight to it and starts
// the timer of the query tool tip; DescribePick opens the dialog for a click and writes the texts of the debug query.
#include <math.h>
#include <string.h>
#include <list>
#include <map>
#include <string>
#include "gzcom.h"
#include "SC4Rect.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneManager.h"
#pragma intrinsic(fabs)
#include "cISC4Occupant.h"
#include "cS3DVector3.h"

extern float gUnsetComponent_00B21858;      // fill value of an unset vector component

__forceinline bool operator==(const cS3DVector3 &vector, const cS3DVector3 &other)
{
	return (float)fabs(vector.x - other.x) < 0.0001f && (float)fabs(vector.y - other.y) < 0.0001f && (float)fabs(vector.z - other.z) < 0.0001f;
}

class cISCPropertyHolder;

extern cISC4LotManager *gLotManager;        // 0x00B43D08

extern cISC4City *gCity;                    // 0x00B43CEC

// Filters for the pick below: the second base and the reference count come from the constructor 0x005EA080.
class cISC4OccupantFilter : public cIGZUnknown
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // +0x0C
};
class cISC4OccupantFilterCreator
{
public:
	virtual void vfn_b_0x00();
};
class cSC4OccupantFilter : public cISC4OccupantFilter, public cISC4OccupantFilterCreator
{
public:
	cSC4OccupantFilter();                   // 0x005EA080
	static void *operator new(size_t size); // 0x005E55E0
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	uint32_t refCount;                      // +0x08
};
class cSC4QueryRouteOccupantFilter : public cSC4OccupantFilter       // vtables 0x00A909E4, 0x00A909CC
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);    // 0x004C39A0
};
class cSC4HoverQueriableOccupantFilter : public cSC4OccupantFilter           // vtables 0x00A909B0, 0x00A90998
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);    // 0x004C37B0
};

class cISC4PickResult : public cIGZUnknown
{
public:
	virtual cIGZUnknown *GetObject();   // +0x0C
};

class cISC4ViewRenderer
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3C();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4C();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5C();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6C();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7C();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8C();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9C();
	virtual void vfn_0xA0(); virtual void vfn_0xA4(); virtual void vfn_0xA8(); virtual void vfn_0xAC();
	virtual void vfn_0xB0(); virtual void vfn_0xB4(); virtual void vfn_0xB8(); virtual void vfn_0xBC();
	virtual void vfn_0xC0(); virtual void vfn_0xC4(); virtual void vfn_0xC8(); virtual void vfn_0xCC();
	virtual void vfn_0xD0(); virtual void vfn_0xD4(); virtual void vfn_0xD8(); virtual void vfn_0xDC();
	virtual void vfn_0xE0(); virtual void vfn_0xE4(); virtual void vfn_0xE8(); virtual void vfn_0xEC();
	virtual void vfn_0xF0(); virtual void vfn_0xF4(); virtual void vfn_0xF8(); virtual void vfn_0xFC();
	virtual void vfn_0x100();
	virtual bool Pick(int x, int y, cISC4OccupantFilter *filter, cISC4PickResult **result);   // +0x104
};
extern cISC4ViewRenderer *gViewRenderer;    // 0x00B43DD0

class cISC43DRender
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3C();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4C();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5C();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6C();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7C();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8C();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9C();
	virtual void vfn_0xA0(); virtual void vfn_0xA4(); virtual void vfn_0xA8(); virtual void vfn_0xAC();
	virtual void vfn_0xB0(); virtual void vfn_0xB4(); virtual void vfn_0xB8(); virtual void vfn_0xBC();
	virtual void vfn_0xC0(); virtual void vfn_0xC4(); virtual void vfn_0xC8(); virtual void vfn_0xCC();
	virtual void vfn_0xD0(); virtual void vfn_0xD4(); virtual void vfn_0xD8(); virtual void vfn_0xDC();
	virtual void vfn_0xE0(); virtual void vfn_0xE4(); virtual void vfn_0xE8(); virtual void vfn_0xEC();
	virtual void vfn_0xF0(); virtual void vfn_0xF4(); virtual void vfn_0xF8(); virtual void vfn_0xFC();
	virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10C();
	virtual void vfn_0x110(); virtual void vfn_0x114();
	virtual void Invalidate();   // +0x118
	virtual bool IsCameraMoving();   // +0x11C
};

struct tViewPoint
{
	tViewPoint(int newX, int newY) : x(newX), y(newY) {}
	int x, y;
};

class cISC4View : public cIGZUnknown
{
public:
	virtual cISC43DRender *GetRenderer();   // +0x0C
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void SetCursorPosition(const tViewPoint &point);   // +0x3C
};

class cISC4View3DWin
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3C();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4C();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5C();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6C();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7C();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8C();
	virtual bool PickTerrain(int x, int y, cS3DVector3 &position, bool flag);   // +0x90
	virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9C(); virtual void vfn_0xA0();
	virtual void ClearCursorText(uint32_t cursor);   // +0xA4
};

class cSC4ViewInputControlQuery;
class cToolTipTimer
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void Start(int delay, cSC4ViewInputControlQuery *owner);   // +0x18
	virtual void Stop();                                               // +0x1C
	char pad_0x04[0x24];
};

void GetPropertyValue(cISCPropertyHolder *properties, uint32_t id, bool &value);   // 0x005FD390

class cSC4ViewInputControlQuery   // TODO(layout): only the members used here
{
public:
	bool OnMouseMove(int x, int y, uint32_t modifiers);
	void HighlightLotParts(int highlight);      // 0x004CACC0
	static bool PickQueriableOccupant(int x, int y, cISC4Occupant *&occupant, cISC4OccupantFilter *filter);
	static void DescribeDemand(int x, int z, cRZString &description);
	static void DescribePopulation(int x, int z, cRZString &description);
	static void DescribeCell(uint32_t zone, const cS3DVector3 &position, cRZString &description);
	static void DescribePick(int x, int y, cRZString &query, cRZString &extra, cRZString &extra2, bool dumpCell);
	static void DescribeBuilding(cISC4Occupant *occupant, cRZString &description);   // 0x004CCF60
	static void PlayOccupantQuerySound(cISC4Occupant *occupant);                     // 0x004C4F40
	static void DoNeighborConnectionQueryDialog(cISC4Occupant *occupant);            // 0x004CC6E0
	static void DoQueryDialog(cISC4Occupant *occupant);                              // 0x004D3C30
	static void DoZoneBasedQueryDialog(uint32_t zone, int x, int z);                 // 0x004CCCB0
	static void WriteDetailedDebugInfo(int x, int z);                                // 0x004D12A0

	char pad_0x00[0x1c];
	cISC4View3DWin *window;                     // +0x1c
	char pad_0x20[0x2c - 0x20];
	cISC4Occupant *highlighted;                 // +0x2c
	char pad_0x30[0x40 - 0x30];
	int savedHighlight;                         // +0x40
	cRZAutoRefCount<cISC4View> view;            // +0x44
	char pad_0x48[0x50 - 0x48];
	cToolTipTimer timer;                        // +0x50
	bool timerRunning;                          // +0x78
	char pad_0x79[3];
	cS3DVector3 cursorPosition;                 // +0x7c
	bool overOccupant;                          // +0x88
	bool toolTipDisabled;                       // +0x89
	char pad_0x8a[2];
	int queryMode;                              // +0x8c
	int toolTipDelay;                           // +0x90
	bool trackPosition;                         // +0x94
};

// The callee is visible: the caller keeps the occupant in a register although its address
// was passed.
#pragma code_seg(".text$004C4C90")
bool cSC4ViewInputControlQuery::PickQueriableOccupant(int x, int y, cISC4Occupant *&occupant, cISC4OccupantFilter *filter)
{
	bool found = false;
	occupant = 0;
	cISC4ViewRenderer *renderer = gViewRenderer;
	if (renderer)
	{
		cISC4PickResult *result;
		if (renderer->Pick(x, y, filter, (result = 0, &result)))   // as in the integrated source
		{
			cIGZUnknown *object = result->GetObject();
			void *picked;
			if (object && object->QueryInterface(0x26bb767e, &picked))
			{
				occupant = static_cast<cISC4Occupant *>(picked);
				found = true;
			}
			result->Release();
		}
	}
	return found;
}
#pragma code_seg()

#pragma code_seg(".text$004CBC70")
bool cSC4ViewInputControlQuery::OnMouseMove(int x, int y, uint32_t modifiers)
{
	overOccupant = false;
	if (window)
	{
		bool changed = false;
		cISC4Occupant *occupant = 0;
		cRZAutoRefCount<cISC4OccupantFilter> filter;
		if (queryMode == 1)
			filter = new cSC4QueryRouteOccupantFilter;
		else
			filter = new cSC4HoverQueriableOccupantFilter;

		if (PickQueriableOccupant(x, y, occupant, filter))
		{
			overOccupant = true;
			bool isLotPart = false;
			GetPropertyValue(occupant->AsPropertyHolder(), 0x6a95e503, isLotPart);
			if (isLotPart)
			{
				// query the building instead of the part of its lot
				cRZAutoRefCount<cISC4Lot> lot(gLotManager->GetOccupantLot(occupant));
				if (lot)
				{
					cRZAutoRefCount<cISC4BuildingOccupant> building(lot->GetBuilding());
					if (building)
					{
						occupant->Release();
						occupant = building->AsOccupant();
						occupant->AddRef();
					}
				}
			}
		}

		if (overOccupant)
		{
			if (trackPosition)
				window->PickTerrain(x, y, cursorPosition, false);
		}
		else
		{
			cS3DVector3 position(gUnsetComponent_00B21858);
			if (window->PickTerrain(x, y, position, false))
			{
				int cellX, cellZ;
				gCity->PositionToCell(position.x, position.z, cellX, cellZ);
				cRZAutoRefCount<cISC4Lot> lot(gLotManager->GetLot(cellX, cellZ, false));
				if (lot)
				{
					cRZAutoRefCount<cISC4BuildingOccupant> building(lot->GetBuilding());
					if (queryMode == 1)
					{
						if (building && filter->IsOccupantIncluded(building->AsOccupant()))
						{
							occupant = building->AsOccupant();
							occupant->AddRef();
							overOccupant = true;
						}
					}
					else if (building && building->AsOccupant()->IsOccupantGroup(0x1006))
					{
						occupant = building->AsOccupant();
						occupant->AddRef();
					}
				}
				if (queryMode != 1)
					overOccupant = true;
			}
			if (!(cursorPosition == position))
			{
				cursorPosition = position;
				if (!occupant)
					changed = true;
			}
		}

		if (occupant != highlighted)
		{
			changed = true;
			if (highlighted)
			{
				highlighted->SetHighlight(savedHighlight, 0);
				HighlightLotParts(0);
				highlighted->Release();
			}
			highlighted = occupant;
			if (occupant)
			{
				savedHighlight = occupant->GetHighlight();
				highlighted->SetHighlight(7, 0);
				HighlightLotParts(7);
				highlighted->AddRef();
			}
			else
				savedHighlight = 0;
		}
		if (occupant)
			occupant->Release();

		if (changed)
		{
			window->ClearCursorText(0x2a456cb1);
			view->GetRenderer()->Invalidate();
		}
		if (!toolTipDisabled)
		{
			timer.Stop();
			timerRunning = true;
			timer.Start(toolTipDelay, this);
		}
		if (view && view->GetRenderer()->IsCameraMoving())
			view->SetCursorPosition(tViewPoint(x, y));
	}
	return true;
}
#pragma code_seg()

cIGZFramework *RZGetFramework();
struct AllocHold { cIGZAllocatorService *p; ~AllocHold(); };   // 0x411870
extern cIGZAllocatorService *gListAllocService;   // 0xB207E4

template <class T> class ListAlloc
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc<U> other; };
	ListAlloc() {}
	ListAlloc(const ListAlloc &) {}
	template <class U> ListAlloc(const ListAlloc<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service()
	{
		if (gListAllocService == 0)
		{
			AllocHold hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gListAllocService = hold.p;
		}
		return gListAllocService;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc<T> &, const ListAlloc<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc<T> &, const ListAlloc<U> &) { return false; }

struct cSC4Cell
{
	int x, z;
};

// The upper cell of DescribePick's search. The third member is never used, but the original's frame shows an object of
// 12 bytes: cl shares stack slots in classes of size, and this cell lies with the two 12 byte positions (esp+0x8c) where an
// 8 byte cell joins a 4 byte slot. The type's real name and the meaning of the member are not known.
struct cSC4LastCell : cSC4Cell
{
	int field_0x08;
};
class cISC4LotConfiguration : public cIGZUnknown
{
public:
	virtual uint32_t GetID();   // +0x0c
	virtual void GetName(cRZString &name);   // +0x10
};
class cIGZAudio : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void PlaySound(int count, uint32_t id, int a, int b, int c);   // +0x2c
};
class cISC4NetworkOccupant : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual int PieceId();   // +0x5c
	virtual uint8_t GetRotation();   // +0x60
	virtual char GetFlip();   // +0x64
	virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94();
	virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc(); virtual void vfn_0xc0(); virtual void vfn_0xc4();
	virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc();
	virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8(); virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void vfn_0xf4();
	virtual void vfn_0xf8(); virtual void vfn_0xfc(); virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10c();
	virtual void vfn_0x110(); virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c(); virtual void vfn_0x120(); virtual void vfn_0x124();
	virtual void vfn_0x128(); virtual void vfn_0x12c(); virtual void vfn_0x130(); virtual void vfn_0x134(); virtual void vfn_0x138(); virtual void vfn_0x13c();
	virtual void vfn_0x140(); virtual void vfn_0x144(); virtual void vfn_0x148(); virtual void vfn_0x14c(); virtual void vfn_0x150(); virtual void vfn_0x154();
	virtual void vfn_0x158(); virtual void vfn_0x15c(); virtual void vfn_0x160(); virtual void vfn_0x164(); virtual void vfn_0x168(); virtual void vfn_0x16c();
	virtual void vfn_0x170(); virtual void vfn_0x174(); virtual void vfn_0x178(); virtual void vfn_0x17c();
	virtual void GetModelInfo(uint32_t &id, cS3DVector3 &position, float *floorHeights, float &modelHeight);   // +0x180
};
class cISC4UndergroundOccupant3 : public cISC4NetworkOccupant, public cISC4Occupant
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct cTrafficVolume { char pad_0x00[0x20]; uint16_t count; };
class cISCGrid
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual uint8_t GetCell(int x, int z);   // +0x1c
};
class cISC4TrafficSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual cISCGrid *GetAirPollutingTrafficMap();   // +0x20
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual cTrafficVolume *GetTrafficEdgeDensity(int x, int z, int travelType, int direction);   // +0x30
	virtual cISCGrid *GetTripLengthMap();   // +0x34
	virtual float GetTripScale();   // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual int GetMaxTripCapacity(cISCPropertyHolder *lot, int wealth);   // +0x50
	virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual float GetCapacity(int type, int x, int z);   // +0x5c
};
class cISC4ResidentialSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
	virtual float GetCellEQ(int x, int z);   // +0x8c
	virtual float GetCellHQ(int x, int z);   // +0x90
};
typedef std::list<cISC4Occupant *, ListAlloc<cISC4Occupant *> > tOccupantList;
class cISC4OccupantManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
	virtual bool GetOccupant(cISC4Occupant **occupant, int x, int z, uint32_t type);   // +0x84
	virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual void GetOccupants(tOccupantList &occupants, const cSC4Cell &first, const cSC4Cell &last, uint32_t type, bool flag);   // +0xa4
	virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
	virtual void ReleaseOccupants(tOccupantList &occupants);   // +0xc0
};
class cQueryOccupantFilter : public cSC4OccupantFilter   // vtables 0x00A90B18, 0x00A90B00
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);
};
struct cBuildingInfo
{
	// 0x00414210 (integrated); body visible, because DescribePick frees the name without a vtable store.
	cBuildingInfo() : field_0x28(0), field_0x2c(0), field_0x34(0) {}
	cRZString name;
	int field_0x14[5];
	int field_0x28, field_0x2c, field_0x30, field_0x34;
	int field_0x38[2];
};

extern cISC4View3DWin *gView3DWin;                          // 0x00B43DC4
extern cISC4ZoneManager *gZoneManager;                      // 0x00B43D14
extern cIGZAudio *gAudio;                                   // 0x00B43CB8
extern cISC4TrafficSimulator *gTrafficSimulator;            // 0x00B43DA8
extern cISC4ResidentialSimulator *gResidentialSimulator;    // 0x00B43DA4
extern cISC4OccupantManager *gOccupantManager;              // 0x00B43D0C

// Read through an inline accessor: the original loads the global into a scratch register for the first of the two calls.
inline cISC4ResidentialSimulator *GetResidentialSimulator() { return gResidentialSimulator; }

bool GetUint32Property(cISCPropertyHolder *properties, uint32_t id, uint32_t &value);   // 0x005FD480

// The strings filled by the next three functions are freed without a vtable store in DescribePick, so their
// bodies were visible there.
class cISC4LandValueSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual int GetLandValueType(int x, int z);   // +0x14
	virtual uint8_t GetLandValue(int x, int z);   // +0x18
	virtual cISCGrid *GetIntrinsicLandValueMap();   // +0x1c
};
class cISTETerrain
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual float GetAltitude(float x, float z);   // +0x34
};
class cISC4PowerSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual bool GetSupplyValue(int x, int z);   // +0x4c
};
class cISC4PollutionSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void GetAirValue(int x, int z, int &value);   // +0x1c
	virtual void GetWaterValue(int x, int z, int &value);   // +0x20
	virtual void GetGarbageValue(int x, int z, int &value);   // +0x24
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual char IsRadioactive(int x, int z);   // +0x40
};
class cISC4FlammabilitySimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual cISCGrid *GetFlammabilityGrid();   // +0x14
};
class cISC4LandfillDeveloper
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void GetCapacity(unsigned int &used, unsigned int &total);   // +0x28
};
extern cISC4LandValueSimulator *gLandValueSimulator;        // 0x00B43D88
extern cISTETerrain *gTerrain;                              // 0x00B43CF4
extern cISC4PowerSimulator *gPowerSimulator;                // 0x00B43DA0
extern cISC4PollutionSimulator *gPollutionSimulator;        // 0x00B43D9C
extern cISC4FlammabilitySimulator *gFlammabilitySimulator;  // 0x00B43D7C
extern cISC4LandfillDeveloper *gLandfillDeveloper;          // 0x00B43D28
extern const char *gNetworkNames[6];                        // 0x00B0972C
extern const char *gTravelTypeNames[9];                     // 0x00B09708
class cISC4PopulationMap
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual int16_t GetCell(int x, int z);   // +0x1c
};
class cISC4Developer
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual int GetGroup();   // +0x18
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
	virtual cISC4PopulationMap *GetPopulationMap();   // +0x34
};
class cISC4DeveloperManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual cISC4Developer *GetDeveloper(uint32_t purpose);   // +0x80
};
extern cISC4DeveloperManager *gDeveloperManager;
template <class T> class cISC4SimMap
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual T GetCell(int x, int z);                             // +0x1C
};
class cISC4GrowthDeveloper
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
	virtual cISC4SimMap<int16_t> *GetDesirabilityMap();                   // +0x34
	virtual cISC4SimMap<uint16_t> *GetCapacityMap();                // +0x38
	virtual void vfn_0x3c();
	virtual cISC4SimMap<uint16_t> *GetMaxCapacityMap();         // +0x40
};
class cISC4BuildingDevelopmentSimulator                                       // 0xB43D68
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
	virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual cISC4GrowthDeveloper *GetDeveloper(int purpose);             // +0x80
};
extern cISC4BuildingDevelopmentSimulator *gDemandSimulator;
#pragma code_seg(".text$004CD820")
void cSC4ViewInputControlQuery::DescribeDemand(int x, int z, cRZString &description)
{
	cISC4BuildingDevelopmentSimulator *simulator = gDemandSimulator;
	cRZString text;
	switch (gZoneManager->GetZoneType(x, z))
	{
	case 4:
	case 5:
	case 6:
	{
		int16_t servicesLow = simulator->GetDeveloper(0x3110)->GetDesirabilityMap()->GetCell(x, z);
		int16_t servicesMedium = simulator->GetDeveloper(0x3120)->GetDesirabilityMap()->GetCell(x, z);
		int16_t servicesHigh = simulator->GetDeveloper(0x3130)->GetDesirabilityMap()->GetCell(x, z);
		int16_t officeMedium = simulator->GetDeveloper(0x3320)->GetDesirabilityMap()->GetCell(x, z);
		int16_t officeHigh = simulator->GetDeveloper(0x3330)->GetDesirabilityMap()->GetCell(x, z);
		text.Sprintf("Cs demand: d$:%d; d$$:%d; d$$$:%d\nCo demand d$$:%d; d$$$:%d\n",
			servicesLow, servicesMedium, servicesHigh, officeMedium, officeHigh);
		break;
	}
	case 1:
	case 2:
	case 3:
	{
		cISC4GrowthDeveloper *demand = simulator->GetDeveloper(0x1010);
		uint16_t lowMaximum = demand->GetMaxCapacityMap()->GetCell(x, z);
		uint16_t lowCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t low = demand->GetDesirabilityMap()->GetCell(x, z);
		demand = simulator->GetDeveloper(0x1020);
		uint16_t mediumMaximum = demand->GetMaxCapacityMap()->GetCell(x, z);
		uint16_t mediumCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t medium = demand->GetDesirabilityMap()->GetCell(x, z);
		demand = simulator->GetDeveloper(0x1030);
		uint16_t highMaximum = demand->GetMaxCapacityMap()->GetCell(x, z);
		uint16_t highCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t high = demand->GetDesirabilityMap()->GetCell(x, z);
		text.Sprintf("R demand mc$:%d, c$:%d, d$:%d\nR demand mc$$:%d, c$$:%d, d$$:%d\nR demand mc$$$:%d, c$$$:%d, d$$$:%d\n",
			lowMaximum, lowCapacity, low, mediumMaximum, mediumCapacity, medium, highMaximum, highCapacity, high);
		break;
	}
	case 7:
	case 8:
	case 9:
	{
		cISC4GrowthDeveloper *demand = simulator->GetDeveloper(0x4100);
		uint16_t resourceMaximum = demand->GetMaxCapacityMap()->GetCell(x, z);
		uint16_t resourceCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t resource = demand->GetDesirabilityMap()->GetCell(x, z);
		demand = simulator->GetDeveloper(0x4200);
		uint16_t dirtyMaximum = demand->GetMaxCapacityMap()->GetCell(x, z);
		uint16_t dirtyCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t dirty = demand->GetDesirabilityMap()->GetCell(x, z);
		demand = simulator->GetDeveloper(0x4300);
		uint16_t manufacturingMaximum = demand->GetMaxCapacityMap()->GetCell(x, z);
		uint16_t manufacturingCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t manufacturing = demand->GetDesirabilityMap()->GetCell(x, z);
		demand = simulator->GetDeveloper(0x4400);
		uint16_t highTechMaximum = demand->GetMaxCapacityMap()->GetCell(x, z);
		uint16_t highTechCapacity = demand->GetCapacityMap()->GetCell(x, z);
		int16_t highTech = demand->GetDesirabilityMap()->GetCell(x, z);
		text.Sprintf("I Demand mc$:%d, c$:%d, d$:%d\nI Demand mc$$d:%d, c$$d:%d, d$$d:%d\nI Demand mc$$m:%d, c$$m:%d, d$$m:%d; mc$$$:%d, c$$$:%d, d$$$:%d\n",
			resourceMaximum, resourceCapacity, resource, dirtyMaximum, dirtyCapacity, dirty,
			manufacturingMaximum, manufacturingCapacity, manufacturing, highTechMaximum, highTechCapacity, highTech);
		break;
	}
	}
	description.append(text);
}
#pragma code_seg()

#pragma code_seg(".text$004CF2B0")
void cSC4ViewInputControlQuery::DescribePopulation(int x, int z, cRZString &description)
{
	cISC4Lot *lot = gLotManager->GetLot(x, z, false);
	if (lot)
	{
		std::map<uint32_t, float> shares;
		lot->GetOccupancyByType(reinterpret_cast<std::map<uint32_t, SC4Percentage> &>(shares));
		for (std::map<uint32_t, float>::iterator it = shares.begin(); it != shares.end(); ++it)
		{
			uint32_t purpose = it->first;
			float share = it->second;
			cRZString name;
			switch (purpose)
			{
			case 0x1010: name = "R$"; break;
			case 0x1020: name = "R$$"; break;
			case 0x1030: name = "R$$$"; break;
			case 0x3110: name = "Cs$"; break;
			case 0x3120: name = "Cs$$"; break;
			case 0x3130: name = "Cs$$$"; break;
			case 0x3320: name = "Co$$"; break;
			case 0x3330: name = "Co$$$"; break;
			case 0x4100: name = "Ir"; break;
			case 0x4200: name = "Id"; break;
			case 0x4300: name = "Im"; break;
			case 0x4400: name = "Ih"; break;
			}
			cISC4Developer *developer = gDeveloperManager->GetDeveloper(purpose);
			int capacity = lot->GetAvailableCapacity(developer->GetGroup(), 0);
			int population = developer->GetPopulationMap()->GetCell(x, z);
			float occupancy = capacity > 0 ? population * 0.01f : 0.0f;
			if (occupancy < 0.0f)
				occupancy = 0.0f;
			else if (occupancy > 1.0f)
				occupancy = 1.0f;
			cRZString line;
			line.Sprintf("%s %.0f%% (%.0f%%), ", name.c_str(), share * 100.0f, occupancy * 100.0f);
			description += line;
		}
		description += "\n";
	}
}
#pragma code_seg()

// codegen-only: visible body of 0x004CE8A0 (not integrated yet: its registers differ), not byte-verified here
inline __declspec(noinline) void cSC4ViewInputControlQuery::DescribeCell(uint32_t zone, const cS3DVector3 &position, cRZString &description)
{
	int x, z;
	gCity->PositionToCell(position.x, position.z, x, z);
	cRZString text;
	cISC4LandValueSimulator *landValueSimulator = gLandValueSimulator;
	int landValue = landValueSimulator->GetIntrinsicLandValueMap()->GetCell(x, z);
	int intrinsicValue = landValueSimulator->GetLandValue(x, z);
	int wealth = landValueSimulator->GetLandValueType(x, z);
	cRZString wealthName;
	switch (wealth)
	{
	case 3: wealthName = "High"; break;
	case 2: wealthName = "Medium"; break;
	case 1: wealthName = "Low"; break;
	}
	cRZString zoneName("Unknown");
	switch (zone)
	{
	case 0: zoneName = "None"; break;
	case 1: zoneName = "R#"; break;
	case 2: zoneName = "R##"; break;
	case 3: zoneName = "R###"; break;
	case 4: zoneName = "C#"; break;
	case 5: zoneName = "C##"; break;
	case 6: zoneName = "C###"; break;
	case 7: zoneName = "Ir"; break;
	case 8: zoneName = "Il"; break;
	case 9: zoneName = "Ih"; break;
	case 10: zoneName = "Military"; break;
	case 11: zoneName = "Airport"; break;
	case 12: zoneName = "Seaport"; break;
	case 13: zoneName = "Spaceport"; break;
	case 14: zoneName = "Landfill"; break;
	case 15: zoneName = "Plopped Bldg"; break;
	}
	int altitude = static_cast<int>(gTerrain->GetAltitude(position.x, position.z));
	cISC4PowerSimulator *powerSimulator = gPowerSimulator;
	cRZString powerName;
	if (powerSimulator->GetSupplyValue(x, z))
		powerName = "Powered";
	else
		powerName = "Unpowered";
	cISC4PollutionSimulator *pollutionSimulator = gPollutionSimulator;
	int air, water, garbage;
	pollutionSimulator->GetAirValue(x, z, air);
	pollutionSimulator->GetWaterValue(x, z, water);
	pollutionSimulator->GetGarbageValue(x, z, garbage);
	int flammability = gFlammabilitySimulator->GetFlammabilityGrid()->GetCell(x, z);
	int radioactive = pollutionSimulator->IsRadioactive(x, z) != 0;
	text.Sprintf("Zoned: %s\nLand Value %d:%d (%s)\nAlt: %d Flam: %d\n%s\nPollution: Air:%d Water:%d Garbage:%d Rad?:%d",
		zoneName.c_str(), landValue, intrinsicValue, wealthName.c_str(), altitude, flammability, powerName.c_str(), air, water, garbage, radioactive);
	if (zone == 14)
	{
		cRZString line;
		unsigned int used = 0;
		unsigned int total = 0;
		gLandfillDeveloper->GetCapacity(used, total);
		line.Sprintf("Used landfill capacity: %.0f%%\n", static_cast<float>(used) / static_cast<float>(total));
		text += line;
	}
	cISC4Occupant *network = 0;
	if (gOccupantManager->GetOccupant(&network, x, z, 0xc772bf98))
	{
		cRZString line;
		cISC4TrafficSimulator *trafficSimulator = gTrafficSimulator;
		float capacities[6];
		float volumes[9];
		float networkVolumes[6];
		int i;
		capacities[0] = 0.0f;
		for (i = 1; i < 6; ++i)
			capacities[i] = trafficSimulator->GetCapacity(i, x, z);
		for (i = 0; i < 9; ++i)
		{
			cTrafficVolume *out = trafficSimulator->GetTrafficEdgeDensity(x, z, i, 0);
			cTrafficVolume *back = trafficSimulator->GetTrafficEdgeDensity(x, z, i, 1);
			volumes[i] = out->count + back->count;
		}
		// networkVolumes[5] is never set in the original either
		networkVolumes[0] = 0.0f;
		networkVolumes[1] = volumes[1] + volumes[4];
		networkVolumes[2] = volumes[3] + volumes[5];
		networkVolumes[3] = volumes[6];
		networkVolumes[4] = volumes[7];
		for (i = 0; i < 6; ++i)
		{
			if (capacities[i] != 0.0f)
			{
				line.Sprintf(" %s: cap(%.0f) vol(%.0f) cong(%.1f)", gNetworkNames[i], capacities[i], networkVolumes[i], networkVolumes[i] / capacities[i]);
				text += line;
			}
		}
		for (i = 0; i < 9; ++i)
		{
			if (volumes[i] != 0.0f)
			{
				line.Sprintf(" %s: %.0f", gTravelTypeNames[i], volumes[i]);
				text += line;
			}
		}
		text += " ";
		network->Release();
	}
	if (gLotManager->GetLot(x, z, 0))
	{
		cISC4TrafficSimulator *trafficSimulator = gTrafficSimulator;
		unsigned char tripLength = trafficSimulator->GetTripLengthMap()->GetCell(x, z);
		if (tripLength != 0)
		{
			float length = trafficSimulator->GetTripScale() * tripLength * (1.0f / 255.0f);
			cRZString line;
			line.Sprintf("Trip length(%.2f) ", length);
			text += line;
		}
		else
			text += "Trip length(n/a) ";
	}
	cISC4Lot *lot = gLotManager->GetLot(x, z, 0);
	if (lot && lot->GetTravelDesignate() == 0)
	{
		cISC4TrafficSimulator *trafficSimulator = gTrafficSimulator;
		cISCPropertyHolder *lotProperties = lot->AsPropertyHolder();
		int lowWealthJobs = trafficSimulator->GetMaxTripCapacity(lotProperties, 0);
		int mediumWealthJobs = trafficSimulator->GetMaxTripCapacity(lotProperties, 1);
		int highWealthJobs = trafficSimulator->GetMaxTripCapacity(lotProperties, 2);
		cRZString line;
		line.Sprintf("Jobs %d:%d:%d", lowWealthJobs, mediumWealthJobs, highWealthJobs);
		text += line;
	}
	description += text;
}
#pragma code_seg()

#pragma code_seg(".text$004D4140")
void cSC4ViewInputControlQuery::DescribePick(int x, int y, cRZString &query, cRZString &extra, cRZString &extra2, bool dumpCell)
{
	query = "Query";
	extra = "Query extra: none";
	extra2 = "Query extra2: none";
	cISC4View3DWin *view = gView3DWin;
	cISC4Occupant *building = 0;
	if (view)
	{
		cRZString name("empty");
		bool positionKnown = false;
		cISC4Occupant *occupant = 0;
		bool zoneShown = false;
		bool dialogShown = false;
		cRZAutoRefCount<cQueryOccupantFilter> filter(new cQueryOccupantFilter);
		cS3DVector3 position;
		if (PickQueriableOccupant(x, y, occupant, filter))
		{
			cRZAutoRefCount<cISC4Lot> lot(gLotManager->GetOccupantLot(occupant));
			if (lot)
			{
				cRZAutoRefCount<cISC4BuildingOccupant> owner(lot->GetBuilding());
				if (owner)
				{
					occupant->Release();
					occupant = owner->AsOccupant();
					occupant->AddRef();
				}
			}
		}
		else if (view->PickTerrain(x, y, position, false))
		{
			int cellX, cellZ;
			gCity->PositionToCell(position.x, position.z, cellX, cellZ);
			cRZAutoRefCount<cISC4Lot> lot(gLotManager->GetLot(cellX, cellZ, false));
			if (lot)
			{
				cRZAutoRefCount<cISC4BuildingOccupant> owner(lot->GetBuilding());
				if (owner)
				{
					occupant = owner->AsOccupant();
					occupant->AddRef();
				}
			}
		}
		if (occupant)
		{
			uint32_t type = occupant->GetType();
			PlayOccupantQuerySound(occupant);
			cRZAutoRefCount<cISC4NetworkOccupant> piece;
			if (occupant->QueryInterface(0xa821ef94, piece.AsPPVoid()))
			{
				DoNeighborConnectionQueryDialog(occupant);
				dialogShown = false;
			}
			else
			{
				cRZAutoRefCount<cIGZUnknown> network;
				if (occupant->QueryInterface(0xa8c86142, network.AsPPVoid()))
				{
					DoNeighborConnectionQueryDialog(occupant);
					dialogShown = true;
				}
			}
			if (!dialogShown)
			{
				uint32_t value;
				if (GetUint32Property(occupant->AsPropertyHolder(), 0x2a499f85, value))
				{
					DoQueryDialog(occupant);
					dialogShown = true;
				}
				else
				{
					cS3DVector3 center;
					occupant->GetPosition(&center);
					int cellX, cellZ;
					gCity->PositionToCell(center.x, center.z, cellX, cellZ);
					uint32_t zone = gZoneManager->GetZoneType(cellX, cellZ);
					switch (zone)
					{
					case 11:
					case 12:
					case 14:
						DoZoneBasedQueryDialog(zone, cellX, cellZ);
						dialogShown = true;
						zoneShown = true;
						break;
					default:
					{
						cRZAutoRefCount<cIGZAudio> audio(gAudio);
						if (audio)
							audio->PlaySound(1, 0xaa62c9d5, 0, 0, 0);
						break;
					}
					}
				}
			}
			if (type == 0x278128a0)
			{
				positionKnown = true;
				cBuildingInfo info;
				if (!zoneShown)
				{
					building = occupant;
					occupant->GetPosition(&position);
					occupant->AddRef();
				}
			}
			else if (type == 0xc772bf98)
			{
				positionKnown = true;
				cISC4UndergroundOccupant3 *network;
				cISC4NetworkOccupant *networkPiece;
				if (occupant->QueryInterface(0x4a10afc2, reinterpret_cast<void **>(&network)))
				{
					uint32_t id;
					cS3DVector3 modelPosition;
					float floorHeights[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
					float modelHeight = 0.0f;
					network->GetModelInfo(id, modelPosition, floorHeights, modelHeight);
					network->GetPosition(&position);
					char flip = network->GetFlip();
					int rotation = network->GetRotation();
					int cellX, cellZ;
					gCity->PositionToCell(position.x, position.z, cellX, cellZ);
					query.Sprintf("Query cell (%d, %d): Id %08lx, flip: %s, rotation: %d, model Y Height %f, floor heights %f %f %f %f\n",
						cellX, cellZ, id, flip ? "yes" : "no", rotation, modelHeight, floorHeights[0], floorHeights[1], floorHeights[2], floorHeights[3]);
					network->Release();
				}
				else if (occupant->QueryInterface(0xa821ef94, reinterpret_cast<void **>(&networkPiece)))
				{
					int id = networkPiece->PieceId();
					int rotation = networkPiece->GetRotation();
					int flip = networkPiece->GetFlip() != 0;
					occupant->GetPosition(&position);
					int cellX, cellZ;
					gCity->PositionToCell(position.x, position.z, cellX, cellZ);
					query.Sprintf("Query cell (%d, %d): Piece Id: %08lx, Rotation:%d, Flipped:%d \n", cellX, cellZ, id, rotation, flip);
					cRZString text;
					cISC4TrafficSimulator *traffic = gTrafficSimulator;
					float capacity = traffic->GetCapacity(1, cellX, cellZ);
					if (capacity == 0.0f)
						capacity = traffic->GetCapacity(2, cellX, cellZ);
					int volume = traffic->GetAirPollutingTrafficMap()->GetCell(cellX, cellZ) * 10;
					text.Sprintf(", traffic cap(%.0f) vol(%d) cong(%f)", capacity, volume, volume / capacity);
					query += text;
					if (dumpCell)
						WriteDetailedDebugInfo(cellX, cellZ);
					networkPiece->Release();
				}
			}
			occupant->Release();
			if (zoneShown)
				return;
		}
		if (!positionKnown)
			positionKnown = view->PickTerrain(x, y, position, false);
		if (positionKnown)
		{
			int cellX, cellZ;
			gCity->PositionToCell(position.x, position.z, cellX, cellZ);
			if (!dialogShown)
			{
				uint32_t zone = gZoneManager->GetZoneType(cellX, cellZ);
				switch (zone)
				{
				case 11:
				case 12:
				case 14:
					DoZoneBasedQueryDialog(zone, cellX, cellZ);
					break;
				}
			}
			if (dumpCell)
				WriteDetailedDebugInfo(cellX, cellZ);
			cSC4Cell first = { cellX, cellZ };
			cSC4LastCell last;
			last.x = cellX;
			last.z = cellZ;
			cRZString lotName("no lot template");
			cISC4Lot *lot = gLotManager->GetLot(cellX, cellZ, false);
			if (lot)
			{
				SC4Rect<int32_t> bounds;
				lot->GetBoundingRect(bounds);
				first.x = bounds.left;
				first.z = bounds.top;
				last.x = bounds.right;
				last.z = bounds.bottom;
				lot->GetLocation(cellX, cellZ);
				cISC4LotConfiguration *configuration = lot->GetLotConfiguration();
				if (configuration)
				{
					cRZString configurationName;
					configuration->GetName(configurationName);
					lotName.Sprintf("%s_%08x", configurationName.c_str(), configuration->GetID());
				}
			}
			uint32_t zone = gZoneManager->GetZoneType(cellX, cellZ);
			if (!building)
			{
				tOccupantList occupants;
				gOccupantManager->GetOccupants(occupants, first, last, 0x278128a0, true);
				if (!occupants.empty())
				{
					building = occupants.front();
					building->AddRef();
				}
				gOccupantManager->ReleaseOccupants(occupants);
			}
			if (building)
			{
				DescribeBuilding(building, name);
				cRZString lotText;
				DescribePopulation(cellX, cellZ, lotText);
				cRZString demandText;
				DescribeDemand(cellX, cellZ, demandText);
				extra.Sprintf("%s %s\n", lotText.c_str(), demandText.c_str());
			}
			else
			{
				cRZString text;     // never filled in the original either
				if (!text.empty())
				{
					name += ": ";
					name += text;
				}
				else if (!lot)
					name += ": no lot";
				DescribeDemand(cellX, cellZ, extra);
			}
			{
				cRZString text;
				text.Sprintf(" EQ: %f HQ: %f", GetResidentialSimulator()->GetCellEQ(cellX, cellZ), GetResidentialSimulator()->GetCellHQ(cellX, cellZ));
				extra += text;
			}
			{
				cRZString cellText;
				DescribeCell(zone, position, cellText);
				if (query.Strlen() > 10)
					extra2.Sprintf("[Building %s] [Lot: %s] %s\n", name.c_str(), lotName.c_str(), query.c_str());
				else
					extra2.Sprintf("[Building %s] [Lot: %s]\n", name.c_str(), lotName.c_str());
				query.Sprintf("Query cell (%d, %d): %s\n", cellX, cellZ, cellText.c_str());
			}
		}
	}
	if (building)
		building->Release();
}
#pragma code_seg()
