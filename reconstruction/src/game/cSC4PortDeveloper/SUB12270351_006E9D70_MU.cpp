#include <list>
#include "gzcom.h"

struct cRZRect
{
	int left, top, right, bottom;
};

class cRZCellMapBool_006E9D70
{
public:
	cRZCellMapBool_006E9D70(int width, int height, const bool &value);  // 0x004422A0
	virtual ~cRZCellMapBool_006E9D70() { DestroyData_006E9D70(); }
	void DestroyData_006E9D70();                                        // 0x00441A60

private:
	int field_0x4[4];
};

// Rectangle of cells_006E9D70 with one bool per cell; same steps as the constructor at 0x00442640.
struct cCellRegion_006E9D70
{
	cCellRegion_006E9D70(const cRZRect &rect, bool value)
		: bounds(rect), cells_006E9D70(rect.right - rect.left + 1, rect.bottom - rect.top + 1, value)
	{
	}

	cRZRect bounds;
	cRZCellMapBool_006E9D70 cells_006E9D70;  // +0x10
};

class cISC4Lot_006E9D70 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_006E9D70();
	virtual void vfn_0x10_006E9D70();
	virtual void vfn_0x14_006E9D70();
	virtual void vfn_0x18_006E9D70();
	virtual void vfn_0x1C();
	virtual void vfn_0x20_006E9D70();
	virtual void vfn_0x24_006E9D70();
	virtual void vfn_0x28_006E9D70();
	virtual void vfn_0x2C_006E9D70();
	virtual void vfn_0x30_006E9D70();
	virtual void vfn_0x34_006E9D70();
	virtual void GetBoundingRect(cRZRect &rect);
	virtual void vfn_0x3C_006E9D70();
	virtual void vfn_0x40_006E9D70();
	virtual void vfn_0x44_006E9D70();
	virtual void vfn_0x48_006E9D70();
	virtual void vfn_0x4C_006E9D70();
	virtual void vfn_0x50_006E9D70();
	virtual void vfn_0x54_006E9D70();
	virtual void vfn_0x58_006E9D70();
	virtual void vfn_0x5C_006E9D70();
	virtual void vfn_0x60_006E9D70();
	virtual void vfn_0x64_006E9D70();
	virtual void vfn_0x68_006E9D70();
	virtual void vfn_0x6C_006E9D70();
	virtual void vfn_0x70_006E9D70();
	virtual void vfn_0x74_006E9D70();
	virtual void vfn_0x78_006E9D70();
	virtual void vfn_0x7C_006E9D70();
	virtual void vfn_0x80_006E9D70();
	virtual void vfn_0x84_006E9D70();
	virtual void vfn_0x88_006E9D70();
	virtual void vfn_0x8C_006E9D70();
	virtual void vfn_0x90_006E9D70();
	virtual void vfn_0x94_006E9D70();
	virtual void vfn_0x98_006E9D70();
	virtual void vfn_0x9C_006E9D70();
	virtual void vfn_0xA0_006E9D70();
	virtual void vfn_0xA4_006E9D70();
	virtual void vfn_0xA8_006E9D70();
	virtual void vfn_0xAC_006E9D70();
	virtual void vfn_0xB0_006E9D70();
	virtual void vfn_0xB4_006E9D70();
	virtual uint32_t vfn_0xB8(int index);
};

class cISC4LotManager_006E9D70 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_006E9D70();
	virtual void vfn_0x10_006E9D70();
	virtual void vfn_0x14_006E9D70();
	virtual cISC4Lot_006E9D70 *GetLot(int x, int z, bool create);
};
extern cISC4LotManager_006E9D70 *g_b43d08_006E9D70;

class cISC4DemandSimulator_006E9D70
{
public:
	virtual void vfn_0x00_006E9D70();
	virtual void vfn_0x04_006E9D70();
	virtual void vfn_0x08_006E9D70();
	virtual void vfn_0x0C_006E9D70();
	virtual void vfn_0x10_006E9D70();
	virtual void vfn_0x14_006E9D70();
	virtual void vfn_0x18_006E9D70();
	virtual void vfn_0x1C(uint32_t owner, const uint32_t &itemId, const void *name);
};
extern cISC4DemandSimulator_006E9D70 *g_b43d74_006E9D70;
extern const char DAT_00b4a5a8_006E9D70[];

class cISC4ZoneManager_006E9D70
{
public:
	virtual void vfn_0x00_006E9D70();
	virtual void vfn_0x04_006E9D70();
	virtual void vfn_0x08_006E9D70();
	virtual void vfn_0x0C_006E9D70();
	virtual void vfn_0x10_006E9D70();
	virtual void vfn_0x14_006E9D70();
	virtual void vfn_0x18_006E9D70();
	virtual void vfn_0x1C();
	virtual void vfn_0x20_006E9D70();
	virtual void vfn_0x24_006E9D70();
	virtual void vfn_0x28_006E9D70();
	virtual int PlaceZone(cCellRegion_006E9D70 &region, int zone, bool a, bool b, bool c, bool d, bool e, __int64 *cost, long *count, void *lots);   // +0x2C
};

class cPortLot_006E9D70
{
public:
	virtual ~cPortLot_006E9D70();
	// Copy of 0x006E91C0, expanded here by the original; not byte-verified.
	cISC4Lot_006E9D70 *GetLot()
	{
		if (mLotStale)
		{
			cISC4LotManager_006E9D70 *lotManager = g_b43d08_006E9D70;
			lotManager->AddRef();
			mLot = lotManager->GetLot(mCellX, mCellZ, true);
			if (mLot)
				mLot->AddRef();
			lotManager->Release();
			mLotStale = false;
		}
		return mLot;
	}
	uint32_t GetBudgetItemId() const { return mBudgetItemId; }

	int field_0x04, field_0x08;
	bool mLotStale;            // +0x0C
	int16_t mCellX;
	int16_t mCellZ;
	float mEfficiency;         // +0x14
	bool field_0x18, field_0x19;
	uint32_t mBudgetItemId;    // +0x1C
	cISC4Lot_006E9D70 *mLot;            // +0x20
	int field_0x24;
};

class cSC4PortDeveloper_006E9D70
{
public:
	virtual void vfn_0x00_006E9D70();
	virtual void vfn_0x04_006E9D70();
	virtual void vfn_0x08_006E9D70();
	virtual void vfn_0x0C_006E9D70();
	virtual void vfn_0x10_006E9D70();
	virtual void vfn_0x14_006E9D70();
	virtual void vfn_0x18_006E9D70();
	virtual void vfn_0x1C();
	virtual void vfn_0x20_006E9D70();
	virtual void vfn_0x24_006E9D70();
	virtual void vfn_0x28_006E9D70();
	virtual void vfn_0x2C_006E9D70();
	virtual void vfn_0x30_006E9D70();
	virtual void vfn_0x34_006E9D70();
	virtual void vfn_0x38_006E9D70();
	virtual void vfn_0x3C_006E9D70();
	virtual void vfn_0x40_006E9D70();
	virtual void UpdateBudget_006E9D70();
	void removeLot(cPortLot_006E9D70 *port);

private:
	uint8_t pad_0x04[0x1C];
	cISC4ZoneManager_006E9D70 *mZoneManager;    // +0x20
	uint8_t pad_0x24[0x20];
	std::list<cPortLot_006E9D70 *> mPorts;    // +0x44
};

#pragma code_seg(".text$006E9D70")
void cSC4PortDeveloper_006E9D70::removeLot(cPortLot_006E9D70 *port)
{
	cISC4Lot_006E9D70 *lot = port->GetLot();
	cISC4DemandSimulator_006E9D70 *departments = g_b43d74_006E9D70;
	departments->vfn_0x1C(lot->vfn_0xB8(0), port->GetBudgetItemId(), DAT_00b4a5a8_006E9D70);
	port->mBudgetItemId = 0;

	cRZRect bounds;
	lot->GetBoundingRect(bounds);
	{
		cCellRegion_006E9D70 region(bounds, true);
		mZoneManager->PlaceZone(region, 0, true, true, false, true, false, 0, 0, 0);
	}
	mPorts.remove(port);
	delete port;
	UpdateBudget_006E9D70();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
