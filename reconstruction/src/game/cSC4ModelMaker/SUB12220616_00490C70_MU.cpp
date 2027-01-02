#include "cGZPersistResourceKey.h"
#include "cIS3DModelInstance.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4LotDeveloper.h"
#include "cISCPropertyHolder.h"
#include "cSC4ModelMaker.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$00490C70")
bool cSC4ModelMaker::LoadModelsCommon(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType)
{
	bool result = false;
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	bool isFixed = properties->HasProperty(0xe83a081d);
	int32_t orientation = 0;
	cGZPersistResourceKey key(0, 0, 0);
	uint32_t state = 0;
	cS3DVector3 position;
	occupant->GetPosition(&position);
	if (occupantType == 0x68fd0c69)
		position.y += 0.2f;
	cSC4ModelMakerUtility::GetOccupantOrientationAndState(occupant, state, orientation);
	std::vector<unsigned long> instances(4);
	std::vector<float> offsets(12);
	cSC4ModelMakerUtility::GetAllModelInstanceIDs(instances, &offsets, occupant, zoom, rotation, orientation, isFixed, state, &key.type, &key.group);
	int32_t count = instances.size();
	for (int32_t i = 0, first = 0; i < count; ++i, first += 3)
	{
		cIS3DModelInstance *model;
		key.instance = instances[i];
		if (key.instance != 0)
		{
			float offset[3];
			for (int32_t axis = 0; axis < 3; ++axis)
				offset[axis] = offsets[first + axis];
			if (offset[0] == 0.0f && offset[1] == 0.0f && offset[2] == 0.0f)
				model = AddModel(occupant, key, rotation, orientation, isFixed, &position.x, 0);
			else
				model = AddModel(occupant, key, rotation, orientation, isFixed, &position.x, offset);
		}
		else
		{
			model = 0;
		}
		if (i == 0)
			result = model != 0;
		if (model)
		{
			if (occupantType == 0x278128a0)
			{
				if (i == 0)
				{
					cISC4BuildingOccupant *building;
					if (occupant->QueryInterface(0x87dda3a9, (void **)&building))
					{
						if (!lotDeveloper->GetFoundationByPosition(2, position.x, position.z) && !lotDeveloper->GetFoundationByPosition(1, position.x, position.z) &&
							lotDeveloper->IsLotObjectFoundationRequired(occupant))
							lotDeveloper->AddBuildingFoundation(building, (uint32_t)0);
						building->Release();
					}
					model->SetProperties(model->GetProperties() | 0x40);
				}
			}
			else if (occupantType == 0x74758926)
			{
				model->SetProperties(model->GetProperties() | 0x80);
			}
			else if (occupantType == 0xa823821e)
			{
				uint32_t flags = model->GetProperties() | 0x20;
				if (properties->HasProperty(0x4a70d491))
				{
					flags &= ~1;
					flags |= 2;
				}
				model->SetProperties(flags);
			}
			uint8_t value = 0;
			cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0xe9f0fa86, value);
			if (value)
			{
				SC4DrawAttributes attributes = model->GetDrawAttributes();
				attributes.flags |= 4;
				model->SetDrawAttributes(attributes);
			}
		}
	}
	return result;
}
#pragma code_seg()
