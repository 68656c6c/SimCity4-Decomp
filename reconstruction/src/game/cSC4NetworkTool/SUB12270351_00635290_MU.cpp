#include "cISC4NetworkOccupant.h"
#include "cSC4NetworkTool.h"
struct sRequiredNeighbor_00635290
{
	uint32_t id;
	uint8_t orientation;
	uint8_t packedOffset;
};
typedef std::hash_multimap<uint32_t, std::vector<sRequiredNeighbor_00635290> > RequiredNeighborMap_00635290;
extern RequiredNeighborMap_00635290 gRequiredNeighbors_00635290;                           // 0xB466DC
void UnpackOffset_00635290(uint8_t packedOffset, signed char *x, signed char *z);  // 0x620D80
// Orientation of one piece as seen from another one.
inline int GetRelativeOrientation_00635290(int orientation, int reference)
{
	if ((orientation ^ reference) & 0x80)
		return (orientation + reference) & 0x83;
	return (orientation - reference + 8) & 0x83;
}
#pragma code_seg(".text$00635290")
bool cSC4NetworkTool::VerifyTileSubsets(std::vector<tSolvedCell> &cells)
{
	if (gRequiredNeighbors_00635290.empty())
		return true;
	bool removedAny = false;
	std::vector<tSolvedCell>::iterator piece = cells.begin();
	while (piece != cells.end())
	{
		std::pair<RequiredNeighborMap_00635290::iterator, RequiredNeighborMap_00635290::iterator> range = gRequiredNeighbors_00635290.equal_range(piece->pieceId);
		if (range.first != range.second)
		{
			uint32_t pieceX = piece->cellKey & 0xffff;
			uint32_t pieceZ = piece->cellKey >> 16;
			uint8_t orientation = piece->rotation;
			bool supported = false;
			for (; range.first != range.second; ++range.first)
			{
				bool present = true;
				std::vector<sRequiredNeighbor_00635290>::iterator neighbor = range.first->second.begin();
				std::vector<sRequiredNeighbor_00635290>::iterator last = range.first->second.end();
				for (; neighbor != last; ++neighbor)
				{
					signed char offsetX, offsetZ;
					UnpackOffset_00635290(neighbor->packedOffset, &offsetX, &offsetZ);
					if (orientation & 1)
					{
						signed char rotated = -offsetZ;
						offsetZ = offsetX;
						offsetX = rotated;
					}
					if (orientation & 2)
					{
						offsetX = -offsetX;
						offsetZ = -offsetZ;
					}
					if (orientation & 0x80)
						offsetX = -offsetX;
					uint32_t x = pieceX + offsetX;
					uint32_t z = pieceZ + offsetZ;
					if (x >= cellCountX || z >= cellCountZ)
					{
						present = false;
						break;
					}
					cSC4NetworkCellInfo *cell = worldCache.GetCell((z << 16) + x);
					if (!cell)
					{
						present = false;
						break;
					}
					uint32_t foundId = 0;
					int foundOrientation = 0;
					if (cell->solvedIndex >= 0)
					{
						foundId = cells[cell->solvedIndex].pieceId;
						foundOrientation = cells[cell->solvedIndex].rotation;
					}
					else if (cell->occupant)
					{
						foundId = cell->occupant->PieceId();
						foundOrientation = cell->occupant->GetRotationAndFlip();
					}
					int relative = GetRelativeOrientation_00635290(foundOrientation, orientation);
					if (foundId != neighbor->id || relative != neighbor->orientation)
					{
						present = false;
						break;
					}
				}
				if (present)
				{
					supported = true;
					break;
				}
			}
			if (!supported)
			{
				rejectedCells.insert(piece->cellKey);
				for (std::vector<tSolvedCell>::iterator end = cells.end(), later = piece + 1; later != end; ++later)
				{
					cSC4NetworkCellInfo *cell = worldCache.GetCell(later->cellKey);
					if (cell)
						--cell->solvedIndex;
				}
				cells.erase(piece);
				removedAny = true;
			}
			else
				++piece;
		}
		else
			++piece;
	}
	return !removedAny;
}
#pragma code_seg()
