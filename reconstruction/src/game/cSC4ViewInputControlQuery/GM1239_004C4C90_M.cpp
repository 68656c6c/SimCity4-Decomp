// cSC4ViewInputControlQuery: OnMouseMove (slot 20, +0x50) finds the occupant under the mouse, moves the highlight to it and starts
// the timer of the query tool tip; DescribePick opens the dialog for a click and writes the texts of the debug query.
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <list>
#include <map>
#include <string>
#include "gzcom.h"
#include "SC4Rect.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cRZAutoRefCount.h"
#include "cIGZString.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4NeighborsSimulator.h"
#include "cISC4PlumbingSimulator.h"
#include "cISC4RegionalCity.h"
#include "cISC4Simulator.h"
#include "cISC4ZoneManager.h"
#include "cIGZDate.h"
#pragma intrinsic(fabs)
#include "cISC4Occupant.h"
#include "cS3DVector3.h"

// A copy of cRZString.h with one difference: the constructor from const char * gives std::string the two ends of the text. Needed by
// WriteDetailedDebugInfo only: with std::string(src) cl expands one more constructor of its list of network names (8,133 bytes for
// 8,101). The other functions of this file are the same with either form. Found by the score.
class cRZString : public std::string, public cIGZString
{
public:
	// The constructors, the destructor and operator= are inline: the program has copies of them among the game's functions
	// (addresses below), as cl leaves them when it does not expand a body from a header. The original's temporaries built from
	// const char * also drop the vtable store of the destructor, which cl does only with the body in view.
	cRZString() : refCount(0) {}   // 0x00578390
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // 0x00408BE0
	cRZString(const char *src) : std::string(src, src + strlen(src)), refCount(0) {}   // 0x00408480
	cRZString(const char *src, uint32_t length) : std::string(src, length), refCount(0) {}   // 0x0044ABE0
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}   // 0x004D7ED0
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // 0x00408B90
	cRZString(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}   // 0x0040AE00
	virtual ~cRZString() {}   // 0x00414250
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }   // 0x00424380

	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	bool EndsWith(const char *suffix, uint32_t length);     // 0x0090E478
	void LTrim();       // 0x0090E869: blanks and tabs
	void RTrim();       // 0x0090E887
	void Trim();        // 0x0090E8A6: both ends
	void MakeLower();   // 0x0090EAC5
	void MakeUpper();   // 0x0090EB8E
	cRZString Left(uint32_t count) const;                     // 0x0090F45F
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	cRZString Right(uint32_t count) const;                    // 0x0090F4B3
	cRZString &Strcat(const char *src);                       // 0x0090EA42
	cRZString &Strncpy(const char *src, uint32_t count);      // 0x0090F430: takes at most count characters of src. The original name is not known, Strncpy is a doubtful candidate (Mac build)
	// Take the part up to the first of the delimiters out of the string.
	cRZString SplitToken(const char *delimiters);             // 0x0090E98C
	bool SplitTokenDelimited(char delimiter);                     // 0x0090E5DC: only drops it, our name
	bool SplitTokenDelimited(char delimiter, cRZString &token);   // 0x0090F335
	bool SplitTokenSeparated(char delimiter, cRZString &token);   // 0x0090F39D

	// vtable 0x00A80810. Where a name has more than one signature, the last one declared has the lowest slot.
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // slot 0, 0x0090E1D1
	virtual uint32_t AddRef();   // slot 1, 0x0094D34F
	virtual uint32_t Release();   // slot 2, 0x0090E1F3

	virtual void FromChar(const char *otherStr);   // slot 4, 0x0090F50F
	virtual void FromChar(const char *otherStr, uint32_t length);   // slot 3, 0x0090F546
	virtual const char *ToChar() const;   // slot 5, 0x009D7E63
	virtual const char *Data() const;   // slot 6, 0x009D7E63
	virtual uint32_t Strlen() const;   // slot 7, 0x0090E4B6
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;   // slot 10, 0x0090EC57
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;   // slot 9, 0x0090E242
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;   // slot 8, 0x0090ED5D
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;   // slot 12, 0x0090EE61
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;   // slot 11, 0x0090EF5B
	virtual cIGZString &operator=(const cIGZString &other);   // slot 13, 0x0090E230
	virtual void Copy(const cIGZString &src);   // slot 14, 0x0090E20A
	virtual void Resize(uint32_t newLength);   // slot 15, 0x0090F042
	virtual cIGZString &Append(const char *src, uint32_t srcLen);   // slot 17, 0x0090F053
	virtual cIGZString &Append(const cIGZString &src);   // slot 16, 0x0090F06C
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);   // slot 19, 0x0090F093
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);   // slot 18, 0x0090F0B0
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);   // slot 21, 0x0090FC13
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);   // slot 20, 0x0090FC30
	virtual cIGZString &Erase(uint32_t position, uint32_t length);   // slot 22, 0x0090E4D8
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;   // slot 24, 0x0090F0DB
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;   // slot 23, 0x0090F16C
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;   // slot 26, 0x0090F1FB
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;   // slot 25, 0x0090F28C
	virtual cIGZString &Sprintf(const char *format, ...);   // slot 27, 0x0090F574

protected:
	uint32_t refCount;
};

typedef char cRZString_has_0x14_bytes[sizeof(cRZString) == 0x14 ? 1 : -1];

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

struct cSC4TractDeveloper_GrowthAttemptRecord;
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
	static void WriteDesirabilityEquation(int x, int z, int purpose);                // 0x004C9520
	static void WriteBuildInfo(const cSC4TractDeveloper_GrowthAttemptRecord *attempt);   // 0x004CE440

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

struct cSC4Cell
{
	cSC4Cell() {}
	cSC4Cell(int x, int z) : x(x), z(z) {}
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
	virtual void vfn_0x54();
	virtual bool HasNetwork(int networkType);   // +0x58
	virtual int PieceId();   // +0x5c
	virtual uint8_t GetRotation();   // +0x60
	virtual char GetFlip();   // +0x64
	virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94();
	virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8();
	virtual bool IsConnected(int side, int networkType);   // +0xbc
	virtual void vfn_0xc0(); virtual void vfn_0xc4();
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
struct cTrafficVolume { uint16_t density[4][4]; uint16_t count; };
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
	virtual cISCGrid *GetCommercialTrafficMap();   // +0x24
	virtual cISCGrid *GetCongestionMap();   // +0x28
	virtual void vfn_0x2c();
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
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tOccupantList;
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
	virtual void GetOccupants(tOccupantList &occupants, const cSC4Cell &first, const cSC4Cell &last, uint32_t type, int flag);   // +0xa4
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
template <class T> class cISC4SimMap;
class cISC4LandValueSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual int GetLandValueType(int x, int z);   // +0x14
	virtual uint8_t GetLandValue(int x, int z);   // +0x18
	virtual cISCGrid *GetIntrinsicLandValueMap();   // +0x1c
	virtual void vfn_0x20();
	virtual cISC4SimMap<float> *GetSlopeMap();   // +0x24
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
class cSC4TractDeveloper;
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
	virtual void vfn_0x84(); virtual void vfn_0x88();
	virtual cSC4TractDeveloper *GetTractDeveloper();   // +0x8c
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

struct cSC4CellRect
{
	cSC4Cell topLeft, bottomRight;
};
class cISC4BuildingOccupant::BuildingProfile
{
public:
	int field_0x00;
	int wealth;
	uint16_t capacity;
};
struct cCellPosition { float x, z; };
class cSC4ConstructionOccupant : public cIGZUnknown
{
public:
	char pad_0x04[0x13c];   // TODO(layout): members not used here
	int state;              // +0x140
};
class cSC4TractDeveloper
{
public:
	// (the original element type of the list is cISC4BuildingDevelopmentSimulator::DeveloperType)
	cSC4TractDeveloper_GrowthAttemptRecord *GetLastSuccessfulBuild(int x, int z, std::list<long> purposes);   // 0x00705E90
	cSC4TractDeveloper_GrowthAttemptRecord *GetLastFailedBuild(int x, int z, uint32_t purpose);             // 0x00705FA0
};
class cRZOFStream   // 0x18 bytes
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void SetRZCharStr(const char *text);   // +0x38
	cRZOFStream(const char *path, bool binary, bool b, bool c, bool append);   // 0x0092CEF6
	~cRZOFStream();                                                            // 0x0092B9C3
	void Flush();                                                              // 0x0092BCF7
private:
	char pad_0x04[0x14];   // TODO(layout): integrated in o1/cRZOFStream
};
extern cISC4Simulator *gSimulator;                      // 0x00B43D5C
extern cISC4PlumbingSimulator *gPlumbingSimulator;      // 0x00B43D94
extern cISC4NeighborsSimulator *gNeighborsSimulator;    // 0x00B43D8C
bool IsCellOutsideCity(int x, int z, int flag);         // 0x006CE7A0

// Where QueryDebugOutput writes. File-static: WriteDetailedDebugInfo reads a vtable before it stores this pointer.
static cRZOFStream *gQueryDebugStream;                  // 0x00B21850

#pragma code_seg(".text$004C3750")
void QueryDebugOutput(const char *format, ...)
{
	char text[0x200];
	va_list arguments;
	va_start(arguments, format);
	_vsnprintf(text, sizeof(text) - 1, format, arguments);
	text[sizeof(text) - 1] = 0;
	if (gQueryDebugStream)
		gQueryDebugStream->SetRZCharStr(text);
}
#pragma code_seg()

#pragma code_seg(".text$004C6A60")
// Writes the name of the neighbor city at the other end of a network connection.
static __declspec(noinline) void WriteConnectionInfo(int networkType, int x, int z)
{
	cISC4NeighborsSimulator *neighborManager = gNeighborsSimulator;
	if (IsCellOutsideCity(x, z, 0) && neighborManager->FindConnection(networkType, x, z))
	{
		cRZString cityName("SimNation");
		cISC4RegionalCity *city = neighborManager->FindCityOnOtherSideOfConnection(x, z);
		if (city)
			city->GetCityName(cityName);
		QueryDebugOutput("-> %s ", cityName.c_str());
	}
}
#pragma code_seg()

#pragma code_seg(".text$004D12A0")
// Writes everything known about a cell to Query.txt. Three forms here were found by the score and nothing in the program shows them:
// the two constructors of cSC4Cell, buildings.begin() != buildings.end() in place of !buildings.empty(), and it++ in the network loop.
// Based on the draft of alfrothull; the reads of the traffic simulator pointer follow a note of noratheexplora.
void cSC4ViewInputControlQuery::WriteDetailedDebugInfo(int x, int z)
{
	cRZOFStream stream("Query.txt", true, false, false, false);
	gQueryDebugStream = &stream;
	cCellPosition position;
	gCity->CellCenterToPosition(x, z, position.x, position.z);
	cSC4TractDeveloper *tractDeveloper = gDeveloperManager->GetTractDeveloper();

	cRZString cityName;
	gSimulator->GetSimDate()->DateString(cityName, 0);
	QueryDebugOutput("\n");
	QueryDebugOutput("|-----------------------------------------------------------\n");
	QueryDebugOutput("| Query info for cell (%d, %d) on %s\n", x, z, cityName.c_str());
	QueryDebugOutput("|-----------------------------------------------------------\n");

	cSC4CellRect lotBounds = { cSC4Cell(x, z), cSC4Cell(x, z) };
	cISC4Lot *lot = gLotManager->GetLot(x, z, false);
	if (lot)
	{
		int lotX, lotZ;
		lot->GetLocation(lotX, lotZ);
		uint8_t width, depth;
		lot->GetSize(width, depth);
		cSC4CellRect bounds;
		lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(bounds));
		lotBounds = bounds;

		cRZString stateName;
		int state = lot->GetState();
		switch (state)
		{
		case 0: stateName = "created"; break;
		case 1: stateName = "empty"; break;
		case 2: stateName = "constructing"; break;
		case 3: stateName = "occupied"; break;
		case 4: stateName = "vacant"; break;
		case 5: stateName = "destructing"; break;
		case 6: stateName = "destroyed"; break;
		}
		if (state == 3 || state == 4)
		{
			switch (lot->GetCondition())
			{
			case 0: stateName += " new"; break;
			case 1: stateName += " unpowered"; break;
			case 2: stateName += " distressed1"; break;
			case 3: stateName += " distressed2"; break;
			case 5: stateName += " scorched1"; break;
			case 6: stateName += " scorched2"; break;
			case 4: stateName += " abandoned"; break;
			}
		}

		cRZString facing;
		switch (lot->GetFacing())
		{
		case 0: facing = "north"; break;
		case 1: facing = "east"; break;
		case 2: facing = "south"; break;
		case 3: facing = "west"; break;
		}

		cRZString configurationName("none");
		cISC4LotConfiguration *configuration = lot->GetLotConfiguration();
		if (configuration)
		{
			cRZString name;
			configuration->GetName(name);
			configurationName.Sprintf("%s_%08x", name.c_str(), configuration->GetID());
		}
		QueryDebugOutput("| Lot: (%d, %d) %dx%d, %s-facing, state: %s, configuration: %s\n", lotX, lotZ, width, depth, facing.c_str(), stateName.c_str(), configurationName.c_str());

		if (state == 4)
		{
			cRZString wealth("unknown");
			switch (lot->GetOccupantWealth())
			{
			case 1: wealth = "low"; break;
			case 2: wealth = "medium"; break;
			case 3: wealth = "high"; break;
			}
			cRZString reason("unknown cause");
			switch (lot->GetVacateReason())
			{
			case 1: reason = "low desirability"; break;
			case 2: reason = "lack of power"; break;
			case 3: reason = "lack of water"; break;
			case 4: reason = "terrible commute"; break;
			case 6: reason = "negative demand"; break;
			case 5: reason = "kicked out"; break;
			}
			QueryDebugOutput("| Former occupants were %s wealth and vacated due to %s\n", wealth.c_str(), reason.c_str());
		}
		if (state == 2)
		{
			cISC4Occupant *occupant = 0;
			gOccupantManager->GetOccupant(&occupant, x, z, 0x096e763c);
			if (occupant)
			{
				cIGZUnknown *construction = 0;
				if (occupant->QueryInterface(0x496e7636, (void **)&construction))
				{
					cSC4ConstructionOccupant *constructionOccupant = static_cast<cSC4ConstructionOccupant *>(construction);
					cRZString constructionState("error");
					switch (constructionOccupant->state)
					{
					case 0: constructionState = "Build Base"; break;
					case 1: constructionState = "Build Scaffold"; break;
					case 2: constructionState = "Construct Building"; break;
					case 3: constructionState = "Remove Scaffold"; break;
					case 4: constructionState = "Shutdown"; break;
					}
					QueryDebugOutput("| Construction occupant state: %s\n", constructionState.c_str());
				}
				occupant->Release();
				if (construction)
					construction->Release();
			}
			else
			{
				QueryDebugOutput("| Construction occupant not found\n");
			}
		}

		cISC4TrafficSimulator *traffic = gTrafficSimulator;
		cISCPropertyHolder *lotProperties = lot->AsPropertyHolder();
		int travelJobs1 = traffic->GetMaxTripCapacity(lotProperties, 0);
		int travelJobs2 = traffic->GetMaxTripCapacity(lotProperties, 1);
		int travelJobs3 = traffic->GetMaxTripCapacity(lotProperties, 2);
		float jobs[4];
		lot->GetJobs(jobs);
		cISC4Lot *workplace = lot->GetTravelDesignate();
		if (workplace)
		{
			int workplaceX, workplaceZ;
			workplace->GetLocation(workplaceX, workplaceZ);
			QueryDebugOutput("| Jobs $%.1f $$%.1f $$$%.1f -> (%d, %d)\n", jobs[1], jobs[2], jobs[3], workplaceX, workplaceZ);
		}
		else
		{
			QueryDebugOutput("| Jobs $%.1f $$%.1f $$$%.1f - Travel Jobs $%d $$%d $$$%d\n", jobs[1], jobs[2], jobs[3], travelJobs1, travelJobs2, travelJobs3);
		}
	}

	tOccupantList buildings;
	gOccupantManager->GetOccupants(buildings, lotBounds.topLeft, lotBounds.bottomRight, 0x278128a0, true);
	cISC4Occupant *occupant = 0;
	if (buildings.begin() != buildings.end())
		occupant = buildings.front();
	if (occupant)
	{
		cISC4BuildingOccupant *building = 0;
		if (occupant->QueryInterface(0x87dda3a9, (void **)&building))
		{
			cRZString name;
			static_cast<cIGZString &>(name) = *building->GetExemplarName();
			const cISC4BuildingOccupant::BuildingProfile *level = &building->GetBuildingProfile();
			if (level->capacity)
			{
				cRZString capacity;
				capacity.Sprintf(", %d", level->capacity);
				name += capacity;
			}
			switch (level->wealth)
			{
			case 1: name += " $"; break;
			case 2: name += " $$"; break;
			case 3: name += " $$$"; break;
			}
			QueryDebugOutput("| Building: %s\n", name.c_str());
			building->Release();
		}
		cRZString occupancy;
		DescribePopulation(x, z, occupancy);
		if (!occupancy.empty())
			QueryDebugOutput("| Occupancy--building (tract): %s", occupancy.c_str());
	}
	gOccupantManager->ReleaseOccupants(buildings);

	int zone = gZoneManager->GetZoneType(x, z);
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
	QueryDebugOutput("| Zoned: %s\n", zoneName.c_str());
	QueryDebugOutput("| Altitude: %.1f\n", gTerrain->GetAltitude(position.x, position.z));

	cISC4LandValueSimulator *landValue = gLandValueSimulator;
	int mapValue = landValue->GetIntrinsicLandValueMap()->GetCell(x, z);
	int cellValue = landValue->GetLandValue(x, z);
	int wealth = landValue->GetLandValueType(x, z);
	cRZString wealthName;
	switch (wealth)
	{
	case 1: wealthName = "Low"; break;
	case 2: wealthName = "Medium"; break;
	case 3: wealthName = "High"; break;
	}
	QueryDebugOutput("| Land value, intrinsic: %d, total: %d (%s)\n", mapValue, cellValue, wealthName.c_str());
	QueryDebugOutput("| Slope: %.1f\n", lot ? lot->GetSlope() : landValue->GetSlopeMap()->GetCell(x, z));
	QueryDebugOutput("| Powered: %s\n", gPowerSimulator->GetSupplyValue(x, z) ? "yes" : "no");
	QueryDebugOutput("| Watered: %s\n", gPlumbingSimulator->IsCellWatered(x, z) ? "yes" : "no");
	if (zone == 14)
	{
		uint32_t used = 0;
		uint32_t total = 0;
		gLandfillDeveloper->GetCapacity(used, total);
		QueryDebugOutput("| Landfill use: %d / %d = %.0f%%\n", used, total, (float)used / (float)total);
	}

	// The search area is this one cell. Both corners lie in one 16-byte object; the bytes show that the second half is stored
	// first and passed as the first corner. Both hold the same cell.
	cSC4CellRect cells;
	cells.bottomRight = cSC4Cell(x, z);
	cells.topLeft = cSC4Cell(x, z);
	tOccupantList networks;
	gOccupantManager->GetOccupants(networks, cells.bottomRight, cells.topLeft, 0xc772bf98, -1);
	for (tOccupantList::iterator it = networks.begin(); it != networks.end(); it++)
	{
		cISC4Occupant *occupant = *it;
		cISC4NetworkOccupant *network = 0;
		QueryDebugOutput("| Network: ");
		if (occupant->QueryInterface(0xa821ef94, (void **)&network))
		{
			cRZString networkNames[13] = { "Road", "Rail", "Highway", "Street", "Pipe", "Power Line", "Avenue", "Subway", "Light Rail", "Monorail", "One-Way Road", "Dirt Road", "Ground Highway" };
			int connectionTypes[13] = { 2, 1, 3, 0, 5, 0, 8, 6, 7, 11, 0, 10, 12 };
			for (int i = 0; i < 13; ++i)
			{
				if (connectionTypes[i] && network->HasNetwork(i))
				{
					QueryDebugOutput("%s ", networkNames[i].c_str());
					if (network->IsConnected(0, i))
					{
						QueryDebugOutput("W ");
						WriteConnectionInfo(connectionTypes[i], x - 1, z);
					}
					if (network->IsConnected(1, i))
					{
						QueryDebugOutput("N ");
						WriteConnectionInfo(connectionTypes[i], x, z - 1);
					}
					if (network->IsConnected(2, i))
					{
						QueryDebugOutput("E ");
						WriteConnectionInfo(connectionTypes[i], x + 1, z);
					}
					if (network->IsConnected(3, i))
					{
						QueryDebugOutput("S ");
						WriteConnectionInfo(connectionTypes[i], x, z + 1);
					}
				}
			}
			QueryDebugOutput("\n");
			network->Release();
		}
	}
	gOccupantManager->ReleaseOccupants(networks);

	cISC4TrafficSimulator *traffic = gTrafficSimulator;
	cISCGrid *congestionMap = gTrafficSimulator->GetCongestionMap();
	cISCGrid *volumeMap = traffic->GetCommercialTrafficMap();
	QueryDebugOutput("| Traffic Volume: %d   Traffic Congestion: %d\n", volumeMap->GetCell(x, z), congestionMap->GetCell(x, z));
	for (int travelType = 0; travelType <= 9; ++travelType)
	{
		const cTrafficVolume *volume = traffic->GetTrafficEdgeDensity(x, z, travelType, 0);
		QueryDebugOutput("| Edge Density Matrix for travel type %d (total = %d):\n", travelType, volume->count);
		if (volume->count > 0.0f)
		{
			const cTrafficVolume *reverse = traffic->GetTrafficEdgeDensity(x, z, travelType, 1);
			for (int side = 0; side < 4; ++side)
				QueryDebugOutput("| %3d %3d %3d %3d     %3d %3d %3d %3d\n", volume->density[side][0], volume->density[side][1], volume->density[side][2], volume->density[side][3], reverse->density[side][0], reverse->density[side][1], reverse->density[side][2], reverse->density[side][3]);
		}
	}
	QueryDebugOutput("|-----------------------------------------------------------\n");

	switch (zone)
	{
	case 1:   // residential
	case 2:
	case 3:
	{
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for R$\n");
		WriteDesirabilityEquation(x, z, 0x1010);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for R$$\n");
		WriteDesirabilityEquation(x, z, 0x1020);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for R$$$\n");
		WriteDesirabilityEquation(x, z, 0x1030);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last successful R build\n");
		std::list<long> purposes;
		purposes.push_back(0x1010);
		purposes.push_back(0x1020);
		purposes.push_back(0x1030);
		WriteBuildInfo(tractDeveloper->GetLastSuccessfulBuild(x, z, purposes));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed R$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x1010));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed R$$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x1020));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed R$$$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x1030));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		break;
	}
	case 4:   // commercial
	case 5:
	case 6:
	{
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for Cs$\n");
		WriteDesirabilityEquation(x, z, 0x3110);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for Cs$$\n");
		WriteDesirabilityEquation(x, z, 0x3120);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for Cs$$$\n");
		WriteDesirabilityEquation(x, z, 0x3130);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for Co$$\n");
		WriteDesirabilityEquation(x, z, 0x3320);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for Co$$$\n");
		WriteDesirabilityEquation(x, z, 0x3330);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last successful C build\n");
		std::list<long> purposes;
		purposes.push_back(0x3110);
		purposes.push_back(0x3120);
		purposes.push_back(0x3130);
		purposes.push_back(0x3320);
		purposes.push_back(0x3330);
		WriteBuildInfo(tractDeveloper->GetLastSuccessfulBuild(x, z, purposes));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Cs$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x3110));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Cs$$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x3120));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Cs$$$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x3130));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Co$$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x3320));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Co$$$ build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x3330));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		break;
	}
	case 7:   // industrial
	case 8:
	case 9:
	{
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for I resource\n");
		WriteDesirabilityEquation(x, z, 0x4100);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for I dirty\n");
		WriteDesirabilityEquation(x, z, 0x4200);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for I manufacturing\n");
		WriteDesirabilityEquation(x, z, 0x4300);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Desirability equation for I high tech\n");
		WriteDesirabilityEquation(x, z, 0x4400);
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last successful I build\n");
		std::list<long> purposes;
		purposes.push_back(0x4100);
		purposes.push_back(0x4200);
		purposes.push_back(0x4300);
		purposes.push_back(0x4400);
		WriteBuildInfo(tractDeveloper->GetLastSuccessfulBuild(x, z, purposes));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Ir build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x4100));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Id build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x4200));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Im build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x4300));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|----------------------------------------\n");
		QueryDebugOutput("| \n");
		QueryDebugOutput("| Last failed Iht build\n");
		WriteBuildInfo(tractDeveloper->GetLastFailedBuild(x, z, 0x4400));
		QueryDebugOutput("| \n");
		QueryDebugOutput("|-----------------------------------------------------------\n");
		break;
	}
	}

	stream.Flush();
	gQueryDebugStream = 0;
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
			cSC4Cell first(cellX, cellZ);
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
