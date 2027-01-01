#include "cSC4NetworkTool.h"

inline bool IsMirrored(uint8_t rotation)
{
	return (rotation & 0x80) != 0;
}
// Turns an orientation; a mirrored one turns the other way.
inline uint8_t TurnRotation(const uint8_t &rotation, uint8_t turns, bool mirrored)
{
	return (mirrored ? rotation - turns + 8 : turns + rotation) & 0x83;
}
inline uint8_t TurnRotation(const uint8_t &rotation, uint8_t turns)
{
	return TurnRotation(rotation, turns, IsMirrored(rotation));
}

#pragma code_seg(".text$006337E0")
// Applies the first rule in the range that fits the two neighbouring pieces, seen from this side.
int32_t cSC4NetworkTool::PatchTilePair(const tConflictRuleRange &rules, tSolvedCell &cell, tSolvedCell &neighbor, int32_t side)
{
	uint8_t cellRotation = cell.rotation;
	uint8_t neighborRotation = neighbor.rotation;
	uint8_t turns = static_cast<uint8_t>(side + 2);
	cellRotation = TurnRotation(cellRotation, 8 - turns);
	neighborRotation = TurnRotation(neighborRotation, 8 - turns);
	for (tConflictRules::iterator it = rules.first; it != rules.second; ++it)
	{
		const cSC4NetworkTileConflictRule &rule = it->second;
		if (neighbor.pieceId == rule.from[1].id)
		{
			bool mirrored = false;
			uint8_t cellTurned = cellRotation;
			uint8_t neighborTurned = neighborRotation;
			if ((rule.from[0].rotation ^ cellRotation) & 0x80)
			{
				mirrored = true;
				cellTurned ^= 0x82;
				neighborTurned ^= 0x82;
			}
			if (cellTurned == rule.from[0].rotation && (neighbor.pieceId == 0 || neighborTurned == rule.from[1].rotation))
			{
				if (rule.to[0].id == 0)
					return kBlocked;
				cell.pieceId = rule.to[0].id;
				neighbor.pieceId = rule.to[1].id;
				cell.rotation = rule.to[0].rotation;
				neighbor.rotation = rule.to[1].rotation;
				if (mirrored)
				{
					cell.rotation ^= 0x82;
					neighbor.rotation ^= 0x82;
				}
				cell.rotation = TurnRotation(cell.rotation, turns);
				// The mirror flag is passed here, while the calls above leave it to the overload. Found by trial: with one spelling for all four
				// calls cl assigns other registers.
				neighbor.rotation = TurnRotation(neighbor.rotation, turns, IsMirrored(neighbor.rotation));
				return kReplaced;
			}
		}
	}
	return kNoRule;
}
#pragma code_seg()
