#include "cISC4SimGrid.h"
#include "cS3DVector3.h"
#include "cSC4PollutionSimulator.h"
#include "SC4MessageIDs.h"

// Adds a value to the tracts around one: amount in the middle, edge at the radius.
void AddRadiusEffect(std::vector<std::vector<short> > &tracts, int countX, int countZ, int tractX, int tractZ, float radius, float amount, float edge);   // 0x005E4500
extern "C" void SC4PostMessage2(uint32_t messageID, uint32_t data1, uint32_t data2, uint32_t data3, uint32_t data4, cIGZUnknown *source);

#pragma code_seg(".text$006E7040")
void cSC4PollutionSimulator::AddRadiationToCity(cS3DVector3 &position, float amount, float radius)
{
	if (radius > 0.0f && amount != 0.0f)
	{
		int32_t tractX, tractZ;
		sourceGrids[3]->PositionToTract(position.x, position.z, tractX, tractZ);
		int32_t countX = sourceGrids[3]->GetTractCountX();
		int32_t countZ = sourceGrids[3]->GetTractCountZ();
		sourceGrids[3]->GetTractSize();   // the result is not used
		AddRadiusEffect(sourceGrids[3]->GetGridData(), countX, countZ, tractX, tractZ, radius, amount, 0.0f);
		UpdatePollutionVisualEffect();
		SC4PostMessage2(kSC4MessagePollutionRadiationChange, 0, 0, 0, 0, 0);
	}
}
#pragma code_seg()
