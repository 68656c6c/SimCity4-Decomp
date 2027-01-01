#include <algorithm>
#include <vector>
#include "cISC4NetworkOccupant.h"
#include "cSC4NetworkTool.h"

extern tConflictRules gOverrideRules_00B466D0_00634D70;

extern const int32_t kEdgeStepX_00AA89F8_00634D70[4];
extern const int32_t kEdgeStepZ_00AA8A08_00634D70[4];

// Turns an orientation; a mirrored one turns the other way.
inline uint8_t TurnRotation_00634D70(uint8_t rotation, uint8_t turns)
{
	return ((rotation & 0x80) ? rotation - turns + 8 : turns + rotation) & 0x83;
}
// Applies the first override rule in the range that fits the two neighbouring pieces, seen from this edge.
// (not byte-verified here; 0x006337E0, the function just ahead of the caller in the binary)
inline int32_t cSC4NetworkTool::PatchTilePair(const tConflictRuleRange &rules, tSolvedCell &cell, tSolvedCell &neighbor, int32_t edge)
{
	uint8_t turns = static_cast<uint8_t>(edge + 2);
	uint8_t cellRotation = cell.rotation;
	uint8_t neighborRotation = neighbor.rotation;
	cellRotation = TurnRotation_00634D70(cellRotation, 8 - turns);
	neighborRotation = TurnRotation_00634D70(neighborRotation, 8 - turns);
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
				cell.rotation = TurnRotation_00634D70(cell.rotation, turns);
				neighbor.rotation = TurnRotation_00634D70(neighbor.rotation, turns);
				return kReplaced;
			}
		}
	}
	return kNoRule;
}
#pragma code_seg(".text$00634D70")
// Replaces the pieces of neighbouring cells by the override rules until nothing changes.
bool cSC4NetworkTool::AdjustTileSubsets(std::vector<tSolvedCell> &cells, bool dropBlockedCells)
{
	if (gOverrideRules_00B466D0_00634D70.empty())
		return true;
	int32_t replacementsLeft = std::max(100, static_cast<int>(cells.size() * 8));
	bool changed;
	do
	{
		changed = false;
		for (std::vector<tSolvedCell>::iterator cell = cells.begin(); cell != cells.end(); ++cell)
		{
			int32_t replacements = 0;
nextRound:
			tConflictRuleRange rules = gOverrideRules_00B466D0_00634D70.equal_range(cell->pieceId);
			uint32_t x = cell->cellKey & 0xFFFF;
			uint32_t z = cell->cellKey >> 16;
			if (replacements > 100)
				continue;
			for (int32_t edge = 0; edge < 4; edge++)
			{
				uint32_t neighborKey = ((kEdgeStepZ_00AA8A08_00634D70[edge] + z) << 16) + kEdgeStepX_00AA89F8_00634D70[edge] + x;
				bool isCopy = false;
				cSC4NetworkCellInfo *info = worldCache.GetCell(neighborKey);
				if (info)
				{
					tSolvedCell copy;
					tSolvedCell *neighbor = 0;
					if (info->solvedIndex >= 0)
						neighbor = &cells[info->solvedIndex];
					else if (info->occupant)
					{
						neighbor = &copy;
						copy.cellKey = neighborKey;
						copy.pieceId = info->occupant->PieceId();
						copy.rotation = info->occupant->GetRotationAndFlip();
						isCopy = true;
					}
					if (neighbor && (info->isImmovable || info->isRaised))
					{
						if (!isCopy)
						{
							copy = *neighbor;
							neighbor = &copy;
						}
						copy.pieceId = 0;
						isCopy = true;
					}
					if (neighbor)
					{
						int32_t result = PatchTilePair(rules, *cell, *neighbor, edge);
						bool reversed = false;
						for (;;)
						{
							if (result == kBlocked)
							{
								if (!dropBlockedCells)
									return false;
								rejectedCells.insert(cell->cellKey);
								for (std::vector<tSolvedCell>::iterator later = cell + 1, end = cells.end(); later != end; ++later)
								{
									cSC4NetworkCellInfo *laterInfo = worldCache.GetCell(later->cellKey);
									if (laterInfo)
										--laterInfo->solvedIndex;
								}
								cells.erase(cell);
								changed = true;
								goto endOfPass;
							}
							if (result == kReplaced)
							{
								if (--replacementsLeft < 0)
									return false;
								changed = true;
								if (isCopy)
								{
									int32_t index = cell - cells.begin();
									info->solvedIndex = cells.size();
									cells.push_back(*neighbor);
									cell = cells.begin() + index;
								}
								++replacements;
								goto nextRound;
							}
							if (reversed || !isCopy)
								break;
							// the neighbour is not in the list, so its own rules are tried from here
							result = PatchTilePair(gOverrideRules_00B466D0_00634D70.equal_range(neighbor->pieceId), *neighbor, *cell, (edge - 2) & 3);
							reversed = true;
						}
					}
				}
			}
		}
endOfPass:;
	} while (changed);
	return true;
}
#pragma code_seg()
