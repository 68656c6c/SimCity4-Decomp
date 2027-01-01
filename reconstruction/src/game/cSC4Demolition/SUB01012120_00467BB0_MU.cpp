#include <list>
#include <new>
#include <math.h>
#include "gzcom.h"

// As cRZAutoRefCount.h, with a copy constructor: the elements are copied into list and set nodes.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};

// The list nodes come from the framework's allocator service.
class cIGZFramework
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C_00467BB0();
	virtual void vfn_0x10();
	virtual bool GetSystemService(uint32_t serviceID, uint32_t iid, void **service);   // +0x14
};
cIGZFramework *RZGetFramework();   // 0x008793EC
class cIGZAllocatorService
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void *Allocate(uint32_t size);   // +0x0C
	virtual void Deallocate(void *block);   // +0x10
};
class cRZAllocatorServicePtr_00467BB0   // releases the service, 0x00411870
{
public:
	cRZAllocatorServicePtr_00467BB0() : service(0) {}
	~cRZAllocatorServicePtr_00467BB0();
	cIGZAllocatorService *service;
};
extern cIGZAllocatorService *gListAllocatorService_00467BB0;   // 0x00B207E4

template <class T> class cRZListAllocator_00467BB0
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cRZListAllocator_00467BB0<U> other; };
	cRZListAllocator_00467BB0() {}
	cRZListAllocator_00467BB0(const cRZListAllocator_00467BB0 &) {}
	template <class U> cRZListAllocator_00467BB0(const cRZListAllocator_00467BB0<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_00467BB0()
	{
		if (gListAllocatorService_00467BB0 == 0)
		{
			cRZAllocatorServicePtr_00467BB0 allocator;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&allocator.service);
			gListAllocatorService_00467BB0 = allocator.service;
		}
		return gListAllocatorService_00467BB0;
	}
	T *allocate(size_type count, const void * = 0) { return static_cast<T *>(Service_00467BB0()->Allocate(count * sizeof(T))); }
	void deallocate(T *block, size_type) { Service_00467BB0()->Deallocate(block); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &value) { new (p) T(value); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const cRZListAllocator_00467BB0<T> &, const cRZListAllocator_00467BB0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cRZListAllocator_00467BB0<T> &, const cRZListAllocator_00467BB0<U> &) { return false; }


#define V4_00467BB0(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();

struct cS3DVector3 { float x, y, z; };
template <class T> struct SC4Rect
{
	T left, top, right, bottom;
	SC4Rect(T l, T t, T r, T b) : left(l), top(t), right(r), bottom(b) {}
};

class cISC4Occupant : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); V4_00467BB0(1)
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void GetBoundingBox(cS3DVector3 &minimum, cS3DVector3 &maximum);   // +0x28
};
class cISC4Lot : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); V4_00467BB0(1) V4_00467BB0(2) V4_00467BB0(3) V4_00467BB0(4) V4_00467BB0(5) V4_00467BB0(6) V4_00467BB0(7) V4_00467BB0(8) V4_00467BB0(9) V4_00467BB0(a) V4_00467BB0(b) V4_00467BB0(c) V4_00467BB0(d) V4_00467BB0(e) V4_00467BB0(f)
	V4_00467BB0(10)
	virtual bool GetVerticesAreLocked();                                       // +0x110
};
typedef std::list<cISC4Occupant *, cRZListAllocator_00467BB0<cISC4Occupant *> > OccupantList_00467BB0;
typedef std::list<cRZAutoRefCount<cISC4Lot> > LotList_00467BB0;

class cISC4OccupantFilter : public cIGZUnknown
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // +0x0C
	virtual bool IsOccupantTypeIncluded(uint32_t type);   // +0x10
};
class cISC4OccupantFilterBase2_00467BB0
{
public:
	virtual void vfn_0x00__00467BB0();   // +0x00
};
class cSC4OccupantFilter : public cISC4OccupantFilter, public cISC4OccupantFilterBase2_00467BB0
{
public:
	cSC4OccupantFilter();    // 0x005EA080
	~cSC4OccupantFilter();   // 0x005E95C0
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // 0x005E9630
	virtual bool IsOccupantTypeIncluded(uint32_t type);
protected:
	uint32_t mRefCount;
};
// the filter the occupants are collected with, vtables 0x00A88050 and 0x00A88038
class cSC4OccupantImmovabilityFilter_00467BB0 : public cSC4OccupantFilter
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // 0x00466530
};

class cISC4OccupantManager
{
public:
	V4_00467BB0(0) V4_00467BB0(1) V4_00467BB0(2) V4_00467BB0(3) V4_00467BB0(4) V4_00467BB0(5) V4_00467BB0(6) V4_00467BB0(7) V4_00467BB0(8) V4_00467BB0(9)
	virtual void GetOccupantsByStandardCityCells(OccupantList_00467BB0 &occupants, const int *minimum, const int *maximum, cISC4OccupantFilter *filter, int direction);   // +0xa0
	virtual void vfn_0xa4_00467BB0(); virtual void vfn_0xa8_00467BB0(); virtual void vfn_0xac_00467BB0(); V4_00467BB0(b)
	virtual void ReleaseOccupantList(OccupantList_00467BB0 &occupants);                                   // +0xc0
};
class cISC4LotManager
{
public:
	V4_00467BB0(0) virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual int GetLotsInCellRect(LotList_00467BB0 &lots, int x1, int z1, int x2, int z2, cISC4OccupantFilter *filter);   // +0x1c
};
extern cISC4LotManager *gLotManager_00467BB0;   // 0x00B43D08
class cISTETerrain
{
public:
	V4_00467BB0(0) V4_00467BB0(1) V4_00467BB0(2) virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual float GetAltitudeAtVertex(int x, int z);                             // +0x38
	virtual void vfn_0x3c(); V4_00467BB0(4) V4_00467BB0(5) V4_00467BB0(6) V4_00467BB0(7) V4_00467BB0(8) virtual void vfn_0x90_00467BB0();
	virtual bool IsWaterVertex(unsigned int x, unsigned int z);                                 // +0x94
	virtual void vfn_0x98_00467BB0(); virtual void vfn_0x9c_00467BB0(); V4_00467BB0(a) V4_00467BB0(b) virtual void vfn_0xc0_00467BB0();
	virtual void SetAltitude(const SC4Rect<int> &region, float altitude, bool, uint32_t flags);   // +0xc4
	virtual void vfn_0xc8_00467BB0();
	virtual void SetAltitudeAtVertex(int x, int z, float altitude);              // +0xcc
	V4_00467BB0(d) V4_00467BB0(e) V4_00467BB0(f) V4_00467BB0(10)
	virtual void RedisplayTerrain(bool, bool, const SC4Rect<int> &region, uint32_t flags);   // +0x110
};

class cSC4Demolition   // TODO(layout): only the members used here
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); V4_00467BB0(1) virtual void vfn_0x20();
	virtual int ModifyTerrainHeight(bool apply, bool checkLots, int x1, int z1, int x2, int z2, float altitude,
		cISC4Lot *ignore, uint32_t flags, __int64 *cost);

	char pad_0x04[0x10];
	int cellCountX;                   // +0x14
	int cellCountZ;                   // +0x18
	char pad_0x1c[0xc];
	cISC4OccupantManager *occupantManager;      // +0x28
	cISTETerrain *terrain;            // +0x2c
};

#pragma code_seg(".text$00467BB0")
int cSC4Demolition::ModifyTerrainHeight(bool apply, bool checkLots, int x1, int z1, int x2, int z2, float altitude,
	cISC4Lot *ignore, uint32_t flags, __int64 *cost)
{
	int count = 0;
	SC4Rect<int> region(x1 - 1, z1 - 1, x2, z2);
	cISC4LotManager *lotManager = gLotManager_00467BB0;
	if (region.left < 0)
		region.left = 0;
	if (region.top < 0)
		region.top = 0;
	if (region.right >= cellCountX)
		region.right = cellCountX - 1;
	if (region.bottom >= cellCountZ)
		region.bottom = cellCountZ - 1;

	OccupantList_00467BB0 occupants;
	int direction = checkLots ? -1 : 1;
	cISC4OccupantFilter *filter = new cSC4OccupantImmovabilityFilter_00467BB0;
	filter->AddRef();
	occupantManager->GetOccupantsByStandardCityCells(occupants, &region.left, &region.right, filter, direction);
	filter->Release();

	if (checkLots)
	{
		for (int x = x1; x <= x2; x++)
		{
			for (int z = z1; z <= z2; z++)
			{
				bool isFree = true;
				// codegen-only: checkLots is always true here and both arms are the same call; cl drops the test and the second call. Inferred: the
				// binary shows one call and no test, only the registers at the head of the z loop (00467D00) point to a selected value here.
				if (!(checkLots ? terrain->IsWaterVertex(x, z) : terrain->IsWaterVertex(x, z)) && !(fabs(terrain->GetAltitudeAtVertex(x, z) - altitude) < 0.05f))
				{
					{
						LotList_00467BB0 lots;
						if (lotManager->GetLotsInCellRect(lots, x - 1, z - 1, x, z, 0))
						{
							for (LotList_00467BB0::iterator it = lots.begin(), end = lots.end(); it != end; ++it)
							{
								cISC4Lot *lot = *it;
								if (isFree && lot != ignore && lot->GetVerticesAreLocked())
									isFree = false;
							}
						}
					}
					if (isFree)
					{
						SC4Rect<float> cells((x - 1) * 16 + 1.5f, (z - 1) * 16 + 1.5f, (x + 1) * 16 - 1.5f, (z + 1) * 16 - 1.5f);
						for (OccupantList_00467BB0::iterator it = occupants.begin(), end = occupants.end(); it != end; ++it)
						{
							cS3DVector3 minimum, maximum;
							(*it)->GetBoundingBox(minimum, maximum);
							if (!(cells.right < minimum.x || cells.left > maximum.x || cells.bottom < minimum.z || cells.top > maximum.z))
							{
								isFree = false;
								break;
							}
						}
						if (isFree)
						{
							count++;
							if (apply)
								terrain->SetAltitudeAtVertex(x, z, altitude);
						}
					}
				}
			}
		}
		if (count)
		{
			region.right++;
			region.bottom++;
			terrain->RedisplayTerrain(true, true, region, flags);
		}
	}
	else if (occupants.empty())
	{
		bool isFree = true;
		for (int x = x1; x <= x2; x++)
		{
			for (int z = z1; z <= z2; z++)
			{
				if (fabs(terrain->GetAltitudeAtVertex(x, z) - altitude) > 0.05f)
					count++;
			}
		}
		if (count)
		{
			{
				LotList_00467BB0 lots;
				if (lotManager->GetLotsInCellRect(lots, region.left, region.top, region.right, region.bottom, 0))
				{
					for (LotList_00467BB0::iterator it = lots.begin(), end = lots.end(); it != end; ++it)
					{
						cISC4Lot *lot = *it;
						if (isFree && lot != ignore && lot->GetVerticesAreLocked())
							isFree = false;
					}
				}
			}
			if (isFree && apply)
			{
				SC4Rect<int> vertices(x1, z1, x2, z2);
				if (vertices.left < 0)
					vertices.left = 0;
				if (vertices.top < 0)
					vertices.top = 0;
				if (vertices.right > cellCountX)
					vertices.right = cellCountX;
				if (vertices.bottom > cellCountZ)
					vertices.bottom = cellCountZ;
				terrain->SetAltitude(vertices, altitude, false, flags);
				terrain->RedisplayTerrain(true, true, vertices, flags);
			}
		}
	}
	occupantManager->ReleaseOccupantList(occupants);
	return count;
}
#pragma code_seg()
