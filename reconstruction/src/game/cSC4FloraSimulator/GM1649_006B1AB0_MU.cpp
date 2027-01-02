#include <math.h>
#include "cISC4FloraOccupant.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cS3DVector3.h"
#include "cSC4FloraSimulator.h"

#pragma intrinsic(fabs)

#pragma code_seg(".text$006B1AB0")
void cSC4FloraSimulator::DoTerrainAltitudeChange(const SC4Rect<int32_t> &cells)
{
	SC4OccupantList occupants;
	if (occupantManager->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), reinterpret_cast<const SC4Point<int32_t> *>(&cells.left), reinterpret_cast<SC4Point<int32_t> *>(const_cast<int32_t *>(&cells.right)), 0x74758926, -1))
	{
		for (SC4OccupantList::iterator it = occupants.begin(); it != occupants.end(); ++it)
		{
			cISC4Occupant *occupant = *it;
			cISC4FloraOccupant *flora;
			flora = 0;
			if (occupant->QueryInterface(0xc83dd057, (void **)&flora))
			{
				cS3DVector3 position;
				flora->AsOccupant()->GetPosition(&position);
				float altitude = lotManager->GetLotSavvyTerrainAltitude(position.x, position.z, 0);
				if (isFloraPreserved || (float)fabs(altitude - position.y) < 0.001f)
					AdjustFloraPositionFromTerrainChange(occupant, flora);
				else
					occupantManager->RemoveOccupant(flora->AsOccupant(), true, 0);
			}
			occupant->Release();
			if (flora)
				flora->Release();
		}
		occupants.clear();
	}
}
#pragma code_seg()
