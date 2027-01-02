#include "cSC4Lot.h"
#include "cISC4LotDeveloper.h"
#include "cISC4Occupant.h"
#include "cS3DVector3.h"
#include "cSC4LotConfigurationObject.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

extern cISC4LotDeveloper *DAT_00b43d20;

#pragma code_seg(".text$006BFEA0")
// the object of the configuration that the occupant stands for: the one at the same place
cSC4LotConfigurationObject *cSC4Lot::GetLotConfigurationObject(cISC4Occupant *pOccupant)
{
	if (mConfiguration)
	{
		uint32_t count = mConfiguration->GetLotConfigurationObjectCount();
		std::vector<cSC4LotConfigurationObject> *objects = mConfiguration->GetLotConfigurationObjectArray();
		if (objects)
		{
			cS3DVector3 position;
			pOccupant->GetPosition(&position);
			for (uint32_t i = 0; i < count; i++)
			{
				cSC4LotConfigurationObject *object = &(*objects)[i];
				cS3DVector3 objectPosition;
				int32_t orientation;
				DAT_00b43d20->GetPositionForLotConfigurationObject(this, mConfiguration, object, &objectPosition.x, orientation);
				if ((float)fabs(objectPosition.x - position.x) < 0.1f && (float)fabs(objectPosition.z - position.z) < 0.1f)
					return object;
			}
		}
	}
	return 0;
}
#pragma code_seg()
