// cSC4WinLotConfigurationEditor_0047C660 (name of the function not known): replaces the selected building or flora object of the
// lot in the editor by the next type from the list for this object.
#include <vector>
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

class cISC4BuildingOccupant_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual uint32_t GetBuildingType();   // +0x10
};
class cISC4Lot_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual void vfn_0x10(); virtual void vfn_0x14_0047C660(); virtual void vfn_0x18_0047C660(); virtual void vfn_0x1c_0047C660();
	virtual void vfn_0x20_0047C660(); virtual void vfn_0x24_0047C660(); virtual void vfn_0x28_0047C660(); virtual void vfn_0x2c_0047C660();
	virtual void vfn_0x30_0047C660(); virtual void vfn_0x34_0047C660(); virtual void vfn_0x38_0047C660(); virtual void vfn_0x3c_0047C660();
	virtual void vfn_0x40_0047C660(); virtual void vfn_0x44_0047C660(); virtual void vfn_0x48_0047C660(); virtual void vfn_0x4c_0047C660();
	virtual void vfn_0x50_0047C660(); virtual void vfn_0x54_0047C660(); virtual void vfn_0x58_0047C660(); virtual void vfn_0x5c_0047C660();
	virtual void vfn_0x60_0047C660(); virtual void vfn_0x64_0047C660(); virtual void vfn_0x68_0047C660(); virtual void vfn_0x6c_0047C660();
	virtual void vfn_0x70_0047C660(); virtual void vfn_0x74_0047C660(); virtual void vfn_0x78_0047C660(); virtual void vfn_0x7c_0047C660();
	virtual void vfn_0x80_0047C660(); virtual void vfn_0x84_0047C660(); virtual void vfn_0x88_0047C660(); virtual void vfn_0x8c_0047C660();
	virtual void vfn_0x90_0047C660(); virtual void vfn_0x94_0047C660(); virtual void vfn_0x98_0047C660(); virtual void vfn_0x9c_0047C660();
	virtual void vfn_0xa0_0047C660(); virtual void vfn_0xa4_0047C660(); virtual void vfn_0xa8_0047C660(); virtual void vfn_0xac_0047C660();
	virtual void vfn_0xb0_0047C660(); virtual void vfn_0xb4_0047C660(); virtual void vfn_0xb8_0047C660(); virtual void vfn_0xbc_0047C660();
	virtual cISC4BuildingOccupant_0047C660 *GetBuilding();   // +0xc0
};
class cISC4NatureOccupant_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660();
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0c_0047C660();
	virtual uint32_t vfn_0x10();   // returns the flora type
};
class cISC4Occupant_0047C660
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);   // +0x00
	virtual void vfn_0x04_0047C660();
	virtual uint32_t Release();   // +0x08
	virtual void vfn_0x0c_0047C660(); virtual void vfn_0x10(); virtual void vfn_0x14_0047C660(); virtual void vfn_0x18_0047C660();
	virtual void vfn_0x1c_0047C660();
	virtual void GetPosition(float *position);   // +0x20
	virtual void vfn_0x24_0047C660(); virtual void vfn_0x28_0047C660(); virtual void vfn_0x2c_0047C660(); virtual void vfn_0x30_0047C660();
	virtual void vfn_0x34_0047C660(); virtual void vfn_0x38_0047C660(); virtual void vfn_0x3c_0047C660(); virtual void vfn_0x40_0047C660();
	virtual void vfn_0x44_0047C660(); virtual void vfn_0x48_0047C660(); virtual void vfn_0x4c_0047C660(); virtual void vfn_0x50_0047C660();
	virtual void vfn_0x54_0047C660(); virtual void vfn_0x58_0047C660(); virtual void vfn_0x5c_0047C660(); virtual void vfn_0x60_0047C660();
	virtual void vfn_0x64_0047C660(); virtual void vfn_0x68_0047C660(); virtual void vfn_0x6c_0047C660();
	virtual void SetLotTag(uint32_t tag);   // +0x70
};
class cISC4LotManager_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual void vfn_0x10(); virtual void vfn_0x14_0047C660();
	virtual cISC4Lot_0047C660 *GetLot(int x, int z, bool originOnly);   // +0x18
};
class cISC4LotDeveloper_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual void vfn_0x10(); virtual void vfn_0x14_0047C660(); virtual void vfn_0x18_0047C660(); virtual void vfn_0x1c_0047C660();
	virtual void vfn_0x20_0047C660(); virtual void vfn_0x24_0047C660();
	virtual void ChangeBuilding(cISC4Lot_0047C660 *lot, uint32_t buildingType);   // +0x28
	virtual void vfn_0x2c_0047C660(); virtual void vfn_0x30_0047C660(); virtual void vfn_0x34_0047C660(); virtual void vfn_0x38_0047C660();
	virtual void vfn_0x3c_0047C660(); virtual void vfn_0x40_0047C660(); virtual void vfn_0x44_0047C660(); virtual void vfn_0x48_0047C660();
	virtual void vfn_0x4c_0047C660(); virtual void vfn_0x50_0047C660(); virtual void vfn_0x54_0047C660(); virtual void vfn_0x58_0047C660();
	virtual void vfn_0x5c_0047C660(); virtual void vfn_0x60_0047C660(); virtual void vfn_0x64_0047C660(); virtual void vfn_0x68_0047C660();
	virtual void vfn_0x6c_0047C660(); virtual void vfn_0x70_0047C660(); virtual void vfn_0x74_0047C660(); virtual void vfn_0x78_0047C660();
	virtual void vfn_0x7c_0047C660(); virtual void vfn_0x80_0047C660(); virtual void vfn_0x84_0047C660(); virtual void vfn_0x88_0047C660();
	virtual void vfn_0x8c_0047C660(); virtual void vfn_0x90_0047C660(); virtual void vfn_0x94_0047C660(); virtual void vfn_0x98_0047C660();
	virtual void vfn_0x9c_0047C660(); virtual void vfn_0xa0_0047C660(); virtual void vfn_0xa4_0047C660(); virtual void vfn_0xa8_0047C660();
	virtual void vfn_0xac_0047C660(); virtual void vfn_0xb0_0047C660(); virtual void vfn_0xb4_0047C660(); virtual void vfn_0xb8_0047C660();
	virtual void vfn_0xbc_0047C660(); virtual void vfn_0xc0_0047C660(); virtual void vfn_0xc4_0047C660(); virtual void vfn_0xc8_0047C660();
	virtual void vfn_0xcc_0047C660(); virtual void vfn_0xd0_0047C660(); virtual void vfn_0xd4_0047C660(); virtual void vfn_0xd8_0047C660();
	virtual void vfn_0xdc_0047C660(); virtual void vfn_0xe0_0047C660(); virtual void vfn_0xe4_0047C660(); virtual void vfn_0xe8_0047C660();
	virtual void vfn_0xec_0047C660(); virtual void vfn_0xf0_0047C660(); virtual void vfn_0xf4_0047C660(); virtual void vfn_0xf8_0047C660();
	virtual void vfn_0xfc_0047C660();
	virtual bool GetLotConfigurationObjectOccupant(cISC4Lot_0047C660 *lot, uint32_t objectIndex, cISC4Occupant_0047C660 *&occupant);   // +0x100
};
class cISC4BuildingDevelopmentSimulator_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual void vfn_0x10(); virtual void vfn_0x14_0047C660(); virtual void vfn_0x18_0047C660(); virtual void vfn_0x1c_0047C660();
	virtual void vfn_0x20_0047C660(); virtual void vfn_0x24_0047C660(); virtual void vfn_0x28_0047C660(); virtual void vfn_0x2c_0047C660();
	virtual void vfn_0x30_0047C660(); virtual void vfn_0x34_0047C660(); virtual void vfn_0x38_0047C660(); virtual void vfn_0x3c_0047C660();
	virtual void vfn_0x40_0047C660(); virtual void vfn_0x44_0047C660(); virtual void vfn_0x48_0047C660(); virtual void vfn_0x4c_0047C660();
	virtual void vfn_0x50_0047C660(); virtual void vfn_0x54_0047C660(); virtual void vfn_0x58_0047C660(); virtual void vfn_0x5c_0047C660();
	virtual void vfn_0x60_0047C660(); virtual void vfn_0x64_0047C660(); virtual void vfn_0x68_0047C660(); virtual void vfn_0x6c_0047C660();
	virtual void vfn_0x70_0047C660(); virtual void vfn_0x74_0047C660(); virtual void vfn_0x78_0047C660(); virtual void vfn_0x7c_0047C660();
	virtual void vfn_0x80_0047C660(); virtual void vfn_0x84_0047C660(); virtual void vfn_0x88_0047C660(); virtual void vfn_0x8c_0047C660();
	virtual cISC4LotDeveloper_0047C660 *GetLotDeveloper();   // +0x90
};
class cISC4FloraSimulator_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual void vfn_0x10(); virtual void vfn_0x14_0047C660(); virtual void vfn_0x18_0047C660(); virtual void vfn_0x1c_0047C660();
	virtual void vfn_0x20_0047C660(); virtual void vfn_0x24_0047C660(); virtual void vfn_0x28_0047C660(); virtual void vfn_0x2c_0047C660();
	virtual void vfn_0x30_0047C660(); virtual void vfn_0x34_0047C660(); virtual void vfn_0x38_0047C660(); virtual void vfn_0x3c_0047C660();
	virtual void vfn_0x40_0047C660();
	virtual cISC4Occupant_0047C660 *AddNewFloraOccupant(uint32_t floraType, float *position, int flags);   // +0x44
	virtual void vfn_0x48_0047C660();
	virtual void DemolishFloraOccupant(cISC4Occupant_0047C660 *occupant, int flags);   // +0x4c
};
struct cSC4LotConfigurationObject_0047C660
{
	uint8_t type;         // 0 = building, 4 = flora
	char pad_0x01[0x33];
};
struct cSC4LotConfiguration_0047C660
{
	char pad_0x00[0x90];
	std::vector<cSC4LotConfigurationObject_0047C660> objects;   // +0x90
};
class cSC4LotConfigurationManager_0047C660
{
public:
	virtual void vfn_0x00_0047C660(); virtual void vfn_0x04_0047C660(); virtual void vfn_0x08_0047C660(); virtual void vfn_0x0c_0047C660();
	virtual void vfn_0x10(); virtual void vfn_0x14_0047C660(); virtual void vfn_0x18_0047C660(); virtual void vfn_0x1c_0047C660();
	virtual void vfn_0x20_0047C660(); virtual void vfn_0x24_0047C660(); virtual void vfn_0x28_0047C660(); virtual void vfn_0x2c_0047C660();
	virtual void vfn_0x30_0047C660(); virtual void vfn_0x34_0047C660(); virtual void vfn_0x38_0047C660(); virtual void vfn_0x3c_0047C660();
	virtual void vfn_0x40_0047C660(); virtual void vfn_0x44_0047C660(); virtual void vfn_0x48_0047C660(); virtual void vfn_0x4c_0047C660();
	virtual void vfn_0x50_0047C660(); virtual void vfn_0x54_0047C660(); virtual void vfn_0x58_0047C660(); virtual void vfn_0x5c_0047C660();
	virtual void vfn_0x60_0047C660(); virtual void vfn_0x64_0047C660(); virtual void vfn_0x68_0047C660();
	virtual void GetObjectIDArray(cSC4LotConfigurationObject_0047C660 *object, std::vector<uint32_t> &types) const;   // +0x6c
};
extern cISC4LotManager_0047C660 *DAT_00b43d08_0047C660;
extern cISC4BuildingDevelopmentSimulator_0047C660 *DAT_00b43d68_0047C660;
extern cISC4FloraSimulator_0047C660 *DAT_00b43d80_0047C660;

class cSC4WinLotConfigurationEditor_0047C660
{
public:
	void NextVariant();

	char pad_0x000[0x160];
	cSC4LotConfigurationManager_0047C660 *lotConfigurationManager;   // +0x160, class inferred from the arguments of slot 27
	char pad_0x164[0x190 - 0x164];
	cSC4LotConfiguration_0047C660 *lotConfiguration;        // +0x190
	char pad_0x194[0x1b0 - 0x194];
	cSC4LotConfigurationObject_0047C660 *selectedObject;    // +0x1b0
	char pad_0x1b4[0x1e4 - 0x1b4];
	uint32_t field_0x1e4;
};
// codegen-only: __forceinline, tested alone as plain inline: cl calls it (0.466), the original expands it twice
// The entry after the given one, the first one again after the last
// name inferred
__forceinline uint32_t GetNextType_0047C660(const std::vector<uint32_t> &types, uint32_t type)
{
	uint32_t i;
	for (i = 0; i < types.size(); ++i)
	{
		if (types[i] == type)
			break;
	}
	if (types[i] == type && i != types.size() - 1)
		return types[i + 1];
	return types[0];
}

#pragma code_seg(".text$0047C660")
void cSC4WinLotConfigurationEditor_0047C660::NextVariant()
{
	if (!selectedObject)
		return;
	cISC4Lot_0047C660 *lot = DAT_00b43d08_0047C660->GetLot(1, 1, false);
	if (!lot)
		return;
	std::vector<uint32_t> types;
	lotConfigurationManager->GetObjectIDArray(selectedObject, types);
	if (types.empty())
		return;
	switch (selectedObject->type)
	{
	case 0:
	{
		cISC4BuildingOccupant_0047C660 *building = lot->GetBuilding();
		if (!building)
			return;
		uint32_t type = GetNextType_0047C660(types, building->GetBuildingType());
		DAT_00b43d68_0047C660->GetLotDeveloper()->ChangeBuilding(lot, type);
		field_0x1e4 = type;
		break;
	}
	case 4:
	{
		uint32_t index = -1;
		cISC4Occupant_0047C660 *occupant;   // in this block, not in the if: in the if cl stores the -1 later than 0x0047C6FA
		for (uint32_t i = 0; i < lotConfiguration->objects.size(); ++i)
		{
			if (selectedObject == &lotConfiguration->objects[i])
				index = i;
		}
		if (index != -1)
		{
			if (DAT_00b43d68_0047C660->GetLotDeveloper()->GetLotConfigurationObjectOccupant(lot, index, occupant))
			{
				cISC4NatureOccupant_0047C660 *flora;
				if (occupant->QueryInterface(0xc83dd057, reinterpret_cast<void **>(&flora)))
				{
					uint32_t type = GetNextType_0047C660(types, flora->vfn_0x10());
					float position[3];
					occupant->GetPosition(position);
					DAT_00b43d80_0047C660->DemolishFloraOccupant(occupant, 0);
					cISC4Occupant_0047C660 *newFlora = DAT_00b43d80_0047C660->AddNewFloraOccupant(type, position, 0);
					if (newFlora)
						newFlora->SetLotTag(index);
					flora->Release();
				}
				occupant->Release();
			}
		}
		break;
	}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
