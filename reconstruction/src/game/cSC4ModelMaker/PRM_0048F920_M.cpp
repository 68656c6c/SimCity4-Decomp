#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIS3DModelInstance.h"
#include "cIS3DResModel.h"
#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048F920")
cIS3DModelInstance *cSC4ModelMaker::CreatePlaceHolderModelInstance(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, int32_t orientation, bool isFixed)
{
	uint32_t instances[5];
	cGZPersistResourceKey key;
	SC4Rect<int32_t> cells;
	instances[0] = 0x2a0e0000;
	instances[1] = 0x2a0d0000;
	instances[2] = 0x2a0c0000;
	instances[3] = 0x2a0b0000;
	instances[4] = 0x2a0a0000;
	key.type = 0x5ad0e817;
	key.group = 0xbadb57f1;
	key.instance = 0;
	cIS3DModelInstance *model = 0;
	cIS3DResModel *resource = 0;
	occupant->GetBoundingCityCells(cells);
	int32_t depth = cells.bottom - cells.top;
	int32_t width = cells.right - cells.left;
	int32_t size = std::max(width, depth);
	uint32_t instance;
	if (size <= 1)
	{
		instance = 0x2a0e0000;
	}
	else
	{
		instance = 0x2a0a0000;
		if (size < 5)
			instance = instances[size];
	}
	int32_t modelRotation = rotation * 3;
	if (!isFixed)
		modelRotation += orientation;
	key.instance = cSC4ModelMakerUtility::GetModelProperty1Instance(instance, zoom, modelRotation % 4);
	if (resourceManager->GetResource(key, 0x9ad0e7e3, (void **)&resource, 0, 0))
	{
		resource->GetModelInstance(0, &model);
		resource->Release();
	}
	return model;
}
#pragma code_seg()
