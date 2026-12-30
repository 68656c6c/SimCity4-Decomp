// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <list>
#include <map>
#include <string>
#include "gzcom.h"

// Smart pointer that releases a GZCOM interface when it goes out of scope.
#include "cRZAutoRefCount.h"
#include "cRZString.h"

struct cIGZFramework {
	virtual void vfn_0x00_004CF2B0(); virtual void vfn_0x04_004CF2B0(); virtual void vfn_0x08_004CF2B0(); virtual void vfn_0x0c_004CF2B0(); virtual void vfn_0x10_004CF2B0();
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **out);
};
cIGZFramework *RZGetFramework();
struct cIGZAllocatorService_004CF2B0 {
	virtual void vfn_0x00_004CF2B0(); virtual void vfn_0x04_004CF2B0(); virtual void vfn_0x08_004CF2B0();
	virtual void *Allocate(uint32_t n);
	virtual void Deallocate(void *p);
};
struct AllocHold_004CF2B0 { cIGZAllocatorService_004CF2B0 *p; ~AllocHold_004CF2B0(); };   // 0x411870
extern cIGZAllocatorService_004CF2B0 *gListAllocService_004CF2B0;   // 0xB207E4

template <class T> class ListAlloc_004CF2B0
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_004CF2B0<U> other; };
	ListAlloc_004CF2B0() {}
	ListAlloc_004CF2B0(const ListAlloc_004CF2B0 &) {}
	template <class U> ListAlloc_004CF2B0(const ListAlloc_004CF2B0<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService_004CF2B0 *Service_004CF2B0()
	{
		if (gListAllocService_004CF2B0 == 0)
		{
			AllocHold_004CF2B0 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gListAllocService_004CF2B0 = hold.p;
		}
		return gListAllocService_004CF2B0;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_004CF2B0()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_004CF2B0()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc_004CF2B0<T> &, const ListAlloc_004CF2B0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_004CF2B0<T> &, const ListAlloc_004CF2B0<U> &) { return false; }

struct cSC4CellRect_004CF2B0 { int left, top, right, bottom; };
struct cS3DVector3_004CF2B0 { float x, y, z; };

class cISCPropertyHolder_004CF2B0;
class cISC4Occupant_004CF2B0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004CF2B0(); virtual void vfn_0x10_004CF2B0(); virtual void vfn_0x14_004CF2B0();
	virtual cISCPropertyHolder_004CF2B0 *AsPropertyHolder_004CF2B0();   // +0x18
	virtual uint32_t GetType_004CF2B0();   // +0x1c
	virtual void GetPosition_004CF2B0(cS3DVector3_004CF2B0 &position);   // +0x20
};
class cISC4BuildingOccupant_004CF2B0 : public cIGZUnknown
{
public:
	virtual cISC4Occupant_004CF2B0 *AsOccupant_004CF2B0();   // +0x0c
};
class cISC4LotConfiguration_004CF2B0 : public cIGZUnknown
{
public:
	virtual uint32_t GetID();   // +0x0c
	virtual void GetName_004CF2B0(cRZString &name);   // +0x10
};
class cISC4Lot_004CF2B0 : public cIGZUnknown
{
public:
	virtual int GetID();   // +0x0c
	virtual void vfn_0x10_004CF2B0(); virtual void vfn_0x14_004CF2B0(); virtual void vfn_0x18_004CF2B0(); virtual void vfn_0x1c_004CF2B0(); virtual void vfn_0x20_004CF2B0();
	virtual cISC4LotConfiguration_004CF2B0 *GetLotConfiguration_004CF2B0();   // +0x24
	virtual void vfn_0x28_004CF2B0(); virtual void vfn_0x2c_004CF2B0(); virtual void vfn_0x30_004CF2B0(); virtual void vfn_0x34_004CF2B0();
	virtual void GetBoundingRect_004CF2B0(cSC4CellRect_004CF2B0 &bounds);   // +0x38
	virtual void vfn_0x3c_004CF2B0(); virtual void vfn_0x40_004CF2B0(); virtual void vfn_0x44_004CF2B0(); virtual void vfn_0x48_004CF2B0(); virtual void vfn_0x4c_004CF2B0(); virtual void vfn_0x50_004CF2B0();
	virtual void GetLocation_004CF2B0(int &x, int &z);   // +0x54
	virtual void vfn_0x58_004CF2B0(); virtual void vfn_0x5c_004CF2B0(); virtual void vfn_0x60_004CF2B0(); virtual void vfn_0x64_004CF2B0(); virtual void vfn_0x68_004CF2B0(); virtual void vfn_0x6c_004CF2B0();
	virtual void vfn_0x70_004CF2B0(); virtual void vfn_0x74_004CF2B0(); virtual void vfn_0x78_004CF2B0(); virtual void vfn_0x7c_004CF2B0(); virtual void vfn_0x80_004CF2B0(); virtual void vfn_0x84_004CF2B0();
	virtual void vfn_0x88_004CF2B0(); virtual void vfn_0x8c_004CF2B0(); virtual void vfn_0x90_004CF2B0(); virtual void vfn_0x94_004CF2B0(); virtual void vfn_0x98_004CF2B0(); virtual void vfn_0x9c_004CF2B0();
	virtual void vfn_0xa0_004CF2B0(); virtual void vfn_0xa4_004CF2B0(); virtual void vfn_0xa8_004CF2B0(); virtual void vfn_0xac_004CF2B0(); virtual void vfn_0xb0_004CF2B0(); virtual void vfn_0xb4_004CF2B0();
	virtual void vfn_0xb8_004CF2B0(); virtual void vfn_0xbc_004CF2B0();
	virtual cISC4BuildingOccupant_004CF2B0 *GetBuilding_004CF2B0();   // +0xc0
	virtual void vfn_0xc4_004CF2B0(); virtual void vfn_0xc8_004CF2B0(); virtual void vfn_0xcc_004CF2B0();
	virtual uint16_t GetAvailableCapacity(int developer, int flag);   // +0xd0
	virtual void vfn_0xd4_004CF2B0(); virtual void vfn_0xd8_004CF2B0(); virtual void vfn_0xdc_004CF2B0(); virtual void vfn_0xe0_004CF2B0(); virtual void vfn_0xe4_004CF2B0(); virtual void vfn_0xe8_004CF2B0();
	virtual int vfn_0xec_004CF2B0();   // +0xec
	virtual void vfn_0xf0_004CF2B0(); virtual void vfn_0xf4_004CF2B0();
	virtual void GetOccupancyByType(std::map<uint32_t, float> &shares);   // +0xf8
};
class cISC4LotManager_004CF2B0
{
public:
	virtual void vfn_0x00_004CF2B0(); virtual void vfn_0x04_004CF2B0(); virtual void vfn_0x08_004CF2B0(); virtual void vfn_0x0c_004CF2B0(); virtual void vfn_0x10_004CF2B0(); virtual void vfn_0x14_004CF2B0();
	virtual cISC4Lot_004CF2B0 *GetLot(int x, int z, bool create);   // +0x18
	virtual void vfn_0x1c_004CF2B0(); virtual void vfn_0x20_004CF2B0(); virtual void vfn_0x24_004CF2B0(); virtual void vfn_0x28_004CF2B0(); virtual void vfn_0x2c_004CF2B0(); virtual void vfn_0x30_004CF2B0();
	virtual void vfn_0x34_004CF2B0();
	virtual cISC4Lot_004CF2B0 *GetOccupantLot_004CF2B0(cISC4Occupant_004CF2B0 *occupant);   // +0x38
};

extern cISC4LotManager_004CF2B0 *DAT_00b43d08_004CF2B0;

// 0x004C4C90 (integrated, GM1239_004C4C90_M.cpp)
#pragma code_seg()

// DescribeQuery frees the strings that three functions (004CD820 and 004CE8A0 among them) fill without a vtable store,
// so the bodies of these were visible there.
class cISC4PopulationMap_004CF2B0
{
public:
	virtual void vfn_0x00_004CF2B0(); virtual void vfn_0x04_004CF2B0(); virtual void vfn_0x08_004CF2B0(); virtual void vfn_0x0c_004CF2B0(); virtual void vfn_0x10_004CF2B0(); virtual void vfn_0x14_004CF2B0();
	virtual void vfn_0x18_004CF2B0();
	virtual int16_t GetCell(int x, int z);   // +0x1c
};
class cISC4Developer_004CF2B0
{
public:
	virtual void vfn_0x00_004CF2B0(); virtual void vfn_0x04_004CF2B0(); virtual void vfn_0x08_004CF2B0(); virtual void vfn_0x0c_004CF2B0(); virtual void vfn_0x10_004CF2B0(); virtual void vfn_0x14_004CF2B0();
	virtual int GetGroup();   // +0x18
	virtual void vfn_0x1c_004CF2B0(); virtual void vfn_0x20_004CF2B0(); virtual void vfn_0x24_004CF2B0(); virtual void vfn_0x28_004CF2B0(); virtual void vfn_0x2c_004CF2B0(); virtual void vfn_0x30_004CF2B0();
	virtual cISC4PopulationMap_004CF2B0 *GetPopulationMap();   // +0x34
};
class cISC4DeveloperManager_004CF2B0
{
public:
	virtual void vfn_0x00_004CF2B0(); virtual void vfn_0x04_004CF2B0(); virtual void vfn_0x08_004CF2B0(); virtual void vfn_0x0c_004CF2B0(); virtual void vfn_0x10_004CF2B0(); virtual void vfn_0x14_004CF2B0();
	virtual void vfn_0x18_004CF2B0(); virtual void vfn_0x1c_004CF2B0(); virtual void vfn_0x20_004CF2B0(); virtual void vfn_0x24_004CF2B0(); virtual void vfn_0x28_004CF2B0(); virtual void vfn_0x2c_004CF2B0();
	virtual void vfn_0x30_004CF2B0(); virtual void vfn_0x34_004CF2B0(); virtual void vfn_0x38_004CF2B0(); virtual void vfn_0x3c_004CF2B0(); virtual void vfn_0x40_004CF2B0(); virtual void vfn_0x44_004CF2B0();
	virtual void vfn_0x48_004CF2B0(); virtual void vfn_0x4c_004CF2B0(); virtual void vfn_0x50_004CF2B0(); virtual void vfn_0x54_004CF2B0(); virtual void vfn_0x58_004CF2B0(); virtual void vfn_0x5c_004CF2B0();
	virtual void vfn_0x60_004CF2B0(); virtual void vfn_0x64_004CF2B0(); virtual void vfn_0x68_004CF2B0(); virtual void vfn_0x6c_004CF2B0(); virtual void vfn_0x70_004CF2B0(); virtual void vfn_0x74_004CF2B0();
	virtual void vfn_0x78_004CF2B0(); virtual void vfn_0x7c_004CF2B0();
	virtual cISC4Developer_004CF2B0 *GetDeveloper(uint32_t purpose);   // +0x80
};
extern cISC4DeveloperManager_004CF2B0 *gDeveloperManager_004CF2B0;
#pragma code_seg()

// The bodies of three string-filling callees (0x00414210, 0x004CD820, 0x004CE8A0) were visible in the original
// here: the strings they fill are freed without a vtable store.
#pragma code_seg(".text$004CF2B0")
// (this body compiles to the bytes of 0x004CF2B0)
void DescribeLot_004CF2B0(int x, int z, cRZString &description)
{
	cISC4Lot_004CF2B0 *lot = DAT_00b43d08_004CF2B0->GetLot(x, z, false);
	if (lot)
	{
		std::map<uint32_t, float> shares;
		lot->GetOccupancyByType(shares);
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
			cISC4Developer_004CF2B0 *developer = gDeveloperManager_004CF2B0->GetDeveloper(purpose);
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

#pragma code_seg()

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
