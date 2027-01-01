#include <vector>
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4FloraOccupant.h"
#include "cISC4FloraSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotConfigurationManager.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

extern cISC4LotManager *DAT_00b43d08_0047C660;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_0047C660;
extern cISC4FloraSimulator *DAT_00b43d80_0047C660;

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
void cSC4WinLotConfigurationEditor::CycleSelectedObject()
{
	if (!selectedObject)
		return;
	cISC4Lot *lot = DAT_00b43d08_0047C660->GetLot(1, 1, false);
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
		cISC4BuildingOccupant *building = lot->GetBuilding();
		if (!building)
			return;
		uint32_t type = GetNextType_0047C660(types, building->GetBuildingType());
		DAT_00b43d68_0047C660->GetLotDeveloper()->ChangeBuilding(lot, type);
		selectedBuildingType = type;
		break;
	}
	case 4:
	{
		uint32_t index = -1;
		cISC4Occupant *occupant;   // in this block, not in the if: in the if cl stores the -1 later than 0x0047C6FA
		for (uint32_t i = 0; i < lotConfiguration->objects.size(); ++i)
		{
			if (selectedObject == &lotConfiguration->objects[i])
				index = i;
		}
		if (index != -1)
		{
			if (DAT_00b43d68_0047C660->GetLotDeveloper()->GetLotConfigurationObjectOccupant(lot, index, occupant))
			{
				cISC4FloraOccupant *flora;
				if (occupant->QueryInterface(0xc83dd057, reinterpret_cast<void **>(&flora)))
				{
					uint32_t type = GetNextType_0047C660(types, flora->GetFloraType());
					float position[3];
					occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(position));
					DAT_00b43d80_0047C660->DemolishFloraOccupant(occupant, 0);
					cISC4Occupant *newFlora = DAT_00b43d80_0047C660->AddNewFloraOccupant(type, position, 0);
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
