#include "cSC4NetworkTool.h"

// This function looks only at the low two bits of a side: 0 none, 1, 2 or 3 where the network leaves it.
inline uint8_t GetEdge(uint32_t edges, int side) { return (uint8_t)(edges >> (side * 8)) & 3; }

extern int DAT_00aa89f8_00633C10[];                          // cell step in x per side
extern int DAT_00aa8a08_00633C10[];                          // cell step in z per side

#pragma code_seg(".text$00633C10")
// Puts a turn code (bits 3 and up) on every side of the cell whose network bends there, and on the same side of
// the neighbour when that is one of the given cells. False when an immovable cell would have to change.
bool cSC4NetworkTool::AssignComplexEdgeSubtypes(cSC4NetworkCellInfo *cell, int32_t networkType, const std::hash_set<unsigned long> &cells, bool apply)
{
	cSC4TileNeighborhoodCompact &edges = cell->edges[networkType];
	for (int i = 0; i < 4; ++i)
	{
		int opposite = (i - 2) & 3;
		uint32_t current = edges.edges;
		uint8_t edge = GetEdge(current, i);
		if (!edge)
			continue;
		int turn;
		if (edge & 1)
		{
			uint8_t oppositeEdge = GetEdge(current, opposite);
			bool bends = oppositeEdge != 0;
			if (bends && ((oppositeEdge ^ edge) & 3) == 0 && (edge & 3) == 4 - (int)GetEdge(current, (i - 1) & 3))
				bends = false;
			uint8_t sideEdge = GetEdge(current, (edge == 1) ? (i - 3) & 3 : (i - 1) & 3);
			bool sideContinues = sideEdge == 2 || sideEdge + edge == 4;
			if (!bends)
				continue;
			turn = sideContinues ? 2 : 1;
		}
		else
		{
			if ((edge & 3) != 2)
				continue;
			turn = 0;
			if (GetEdge(current, opposite))
				turn = 1;
			if (GetEdge(current, (i - 1) & 3) == 1)
				turn |= 2;
			if (GetEdge(current, (i - 3) & 3) == 3)
				turn |= 4;
			if (turn == 1 || turn == 0)
				continue;
		}
		uint32_t key = ((DAT_00aa8a08_00633C10[i] + cell->z) << 16) + DAT_00aa89f8_00633C10[i] + cell->x;
		uint8_t condition = (uint8_t)(turn << 3) | edge;
		if (apply)
		{
			if (cell->isImmovable)
				return false;
			edges.SetEdgeCondition(i, condition);
			cell->RecomputeEdgesFromAllTypes();
		}
		if (cells.find(key) != cells.end())
		{
			cSC4NetworkCellInfo *neighbor = GetCellInfo(key);
			if (neighbor)
			{
				neighbor->edges[networkType].SetEdgeCondition(opposite, condition);
				neighbor->RecomputeEdgesFromAllTypes();
			}
		}
		else
		{
			cSC4NetworkCellInfo *neighbor = GetCellInfo(key);
			if (neighbor && neighbor->isImmovable)
				return false;
		}
	}
	return true;
}
#pragma code_seg()
