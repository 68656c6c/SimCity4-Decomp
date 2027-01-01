#include <vector>
#include "cISC4LotConfiguration.h"
#include "cSC4LotConfigurationObject.h"
#include "cSC4LotDeveloper.h"

typedef std::vector<cSC4LotConfigurationObject> tObjectArray_006C7860;

#pragma code_seg(".text$006C7860")
void cSC4LotDeveloper::AddLotProps(cISC4Lot *lot, cISC4LotConfiguration *configuration, bool)
{
	tObjectArray_006C7860 *objects = reinterpret_cast<tObjectArray_006C7860 *>(configuration->GetLotConfigurationObjectArray());
	if (objects)
	{
		for (int i = 0, count = objects->size(); i < count; i++)
		{
			const cSC4LotConfigurationObject *object = &(*objects)[i];
			if (object->type == 1 && !(object->levelOfDetail & 1))
				SelectAndCreateLotProp(lot, i);
		}
	}
}
#pragma code_seg()
