#include <vector>
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISTETerrain.h"

template <class T> struct SC4Rect_00701370
{
	T left, top, right, bottom;
	T Width() const { return right - left; }
	T Height() const { return bottom - top; }
};

extern cISTETerrain *gTerrain_00701370;              // 0xB43CF4
typedef std::vector<std::vector<float> > tCellAltitudes_00701370;
struct cPortLotLayout_00701370
{
	char pad_0x00[0x24];
	tCellAltitudes_00701370 cellAltitudes;                             // +0x24, indexed [x][z] in the lot's own orientation
};
class cPortLot_00701370
{
public:
	cISC4Lot *GetLot();                                 // 0x6E91C0
	int field_0x00;
	int growthStage;
	cPortLotLayout_00701370 *layout;                             // +0x08
};
class cSC4PortDeveloperBase_00701370 { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); void UpdateLotCapacity_00701370(cPortLot_00701370 &portLot); };   // 0x7012A0
class cISC4PortDeveloper_00701370
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void OnNewLotCreated(cPortLot_00701370 &portLot);    // +0x38
};
class cSC4SeaportDeveloper_00701370 : public cSC4PortDeveloperBase_00701370, public cISC4PortDeveloper_00701370
{
public:
	virtual void OnNewLotCreated(cPortLot_00701370 &portLot);
	char pad_0x08[0x2c - 8];
	cISC4City *city;                              // +0x2c
	char pad_0x30[0x64 - 0x30];
	bool lotsChanged;                                   // +0x64
};
#pragma code_seg(".text$00701370")
void cSC4SeaportDeveloper_00701370::OnNewLotCreated(cPortLot_00701370 &portLot)
{
	UpdateLotCapacity_00701370(portLot);
	lotsChanged = true;
	if (portLot.layout->cellAltitudes.empty())
		return;
	cISTETerrain *terrain = gTerrain_00701370;
	terrain->AddRef();
	cISC4Lot *lot = portLot.GetLot();
	SC4Rect_00701370<long> area;
	lot->GetBoundingRect(reinterpret_cast<SC4Rect<int32_t> &>(area));
	if (!portLot.layout->cellAltitudes.empty())
	{
		if (area.Width() * area.Height() == portLot.layout->cellAltitudes[0].size() * portLot.layout->cellAltitudes.size())
		{
			float x, z;
			switch (lot->GetFacing())
			{
			case 0:
				for (long cellZ = area.top; cellZ < area.bottom; ++cellZ)
				{
					for (long cellX = area.left; cellX < area.right; ++cellX)
					{
						city->CellCenterToPosition(cellX, cellZ, x, z);
						terrain->SetAltitudeAtVertex(static_cast<int>(x), static_cast<int>(z), portLot.layout->cellAltitudes[cellX - area.left][cellZ - area.top]);
					}
				}
				break;
			case 2:
				for (long cellZ = area.top; cellZ < area.bottom; ++cellZ)
				{
					for (long cellX = area.left; cellX < area.right; ++cellX)
					{
						city->CellCenterToPosition(cellX, cellZ, x, z);
						terrain->SetAltitudeAtVertex(static_cast<int>(x), static_cast<int>(z), portLot.layout->cellAltitudes[area.right - cellX - 1][area.bottom - cellZ - 1]);
					}
				}
				break;
			case 1:
				for (long cellZ = area.top; cellZ < area.bottom; ++cellZ)
				{
					for (long cellX = area.left; cellX < area.right; ++cellX)
					{
						city->CellCenterToPosition(cellX, cellZ, x, z);
						terrain->SetAltitudeAtVertex(static_cast<int>(x), static_cast<int>(z), portLot.layout->cellAltitudes[area.bottom - cellZ - 1][area.right - cellX - 1]);
					}
				}
				break;
			case 3:
				for (long cellZ = area.top; cellZ < area.bottom; ++cellZ)
				{
					for (long cellX = area.left; cellX < area.right; ++cellX)
					{
						city->CellCenterToPosition(cellX, cellZ, x, z);
						terrain->SetAltitudeAtVertex(static_cast<int>(x), static_cast<int>(z), portLot.layout->cellAltitudes[cellZ - area.top][cellX - area.left]);
					}
				}
				break;
			}
		}
	}
	terrain->Release();
}
#pragma code_seg()
