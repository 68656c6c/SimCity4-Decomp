#include "cISC4FloraOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4Simulator.h"
#include "cS3DVector3.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"
#include "SC4MessageIDs.h"

__forceinline int RoundToInt(float value)
{
	float shifted = value + 12582912.0f;
	return *(int *)&shifted - 0x4B400000;
}

#pragma code_seg(".text$006AFBE0")
// Our name: 0 to 2 while it grows, 3 = dead, 4 = to be removed
static int GetStateForAge(const cSC4StaticFloraData *data, float age)
{
	if (age >= data->removalAge)
		return 4;
	if (age >= data->deathAge)
		return 3;
	if (age >= data->adultAge)
		return 2;
	if (data->adultAge * 0.5f <= age)
		return 1;
	return 0;
}
#pragma code_seg()
#pragma code_seg(".text$006B0A80")
void cSC4FloraSimulator::SimulateExistingFloraOccupant(cISC4FloraOccupant *flora)
{
	uint32_t age = currentDate - flora->GetBirthDate();
	unsigned long type = flora->GetFloraType();
	std::map<uint32_t, cSC4StaticFloraData *>::iterator it = mFloraDataMap.find(type);
	cSC4StaticFloraData *data = it != mFloraDataMap.end() ? it->second : 0;
	int state = flora->GetState();
	if (!data)
		return;
	float ageInDays;
	int newState;
	if (state >= 3)
		goto reset;
	ageInDays = (float)age;
	newState = GetStateForAge(data, ageInDays);
	if (newState >= 3)
	{
reset:
		flora->SetBirthDate(currentDate);
		flora->SetState(0);
		flora->AsOccupant()->PostOccupantMessage(kSC4MessageChangeOccupant, 0);
		return;
	}
	flora->AddRef();
	cS3DVector3 position;
	flora->AsOccupant()->GetPosition(&position);
	bool isSeeding = false;
	float score = GetPropagationScoreForFlora(type, position.x, position.z);
	if (isSimulationEnabled || !(data->flags & 2))
	{
		if (score < data->minScore)
			newState = 4;
		else if (ageInDays >= data->seedingAge)
			isSeeding = true;
	}
	if (state != newState)
	{
		cS3DVector3 high, low;   // not used
		flora->AsOccupant()->GetBoundingBox(&low, &high);
		flora->SetState(newState);
		switch (newState)
		{
		case 1:
		case 2:
			flora->AsOccupant()->PostOccupantMessage(kSC4MessageChangeOccupant, 0);
			break;
		case 3:
			break;
		default:
			occupantManager->RemoveOccupant(flora->AsOccupant(), true, 0);
			break;
		}
	}
	if (isSimulationEnabled && isSeeding)
	{
		uint32_t now = simulator->GetSimDateNumber();
		uint32_t last = flora->GetLastSeedingDate();
		uint32_t seedType = data->firstClusterType;
		if ((float)now > (float)last + data->seedingInterval)
		{
			for (int n = RoundToInt(data->seedCount); n > 0; --n)
			{
				float seedX = (float)random.RandomDoubleRangeUniform(position.x - data->seedDistance, position.x + data->seedDistance);
				float seedZ = (float)random.RandomDoubleRangeUniform(position.z - data->seedDistance, position.z + data->seedDistance);
				if (seedX >= 0.0f && seedX < citySizeX && seedZ >= 0.0f && seedZ < citySizeZ)
					DropSeed(seedType, seedX, seedZ);
				flora->SetLastSeedingDate(now);
			}
		}
	}
	flora->Release();
}
#pragma code_seg()
