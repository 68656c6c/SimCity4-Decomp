#include "cSC4TractDeveloper.h"
#include "GameVector.h"

#pragma code_seg(".text$00707680")
cSC4TractDeveloper::CandidateLot::CandidateLot()
	: action(0), lot(0), cellX(-1), cellZ(-1), facing(-1), width(0), depth(0), existingCapacity(-1), abandonedCapacity(-1), score(-1.0f), bounds(-1, -1, -1, -1),
	  lotCount(0), isCornerLot(false)
{
	ResizeVector(streets, 4, 0u);
	ResizeVector(roads, 4, 0u);
	ResizeVector(avenues, 4, 0u);
	ResizeVector(railroads, 4, 0u);
}
#pragma code_seg()
