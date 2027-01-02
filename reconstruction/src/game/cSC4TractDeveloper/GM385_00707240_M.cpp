#include "cSC4TractDeveloper.h"
#include "GameVector.h"

struct tNineValues { int32_t values[9]; };   // copied as one block

#pragma code_seg(".text$00707240")
cSC4TractDeveloper::CandidateLot &cSC4TractDeveloper::CandidateLot::operator=(const CandidateLot &other)
{
	action = other.action;
	lot = other.lot;
	cellX = other.cellX;
	cellZ = other.cellZ;
	facing = other.facing;
	width = other.width;
	depth = other.depth;
	lots = other.lots;
	existingCapacity = other.existingCapacity;
	abandonedCapacity = other.abandonedCapacity;
	growthStage = other.growthStage;
	wealth = other.wealth;
	score = other.score;
	bounds = other.bounds;
	reinterpret_cast<tNineValues &>(field_0x48) = reinterpret_cast<const tNineValues &>(other.field_0x48);
	lotCount = other.lotCount;
	AssignVector(streets, other.streets);
	AssignVector(roads, other.roads);
	AssignVector(avenues, other.avenues);
	AssignVector(railroads, other.railroads);
	isCornerLot = other.isCornerLot;
	return *this;
}
#pragma code_seg()
