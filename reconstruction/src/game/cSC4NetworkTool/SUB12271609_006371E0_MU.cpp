// Puts the cells of the placed network pieces (intersections) into the list of solved cells.
// The function name and the names tTileInfo_006371E0, baseTile, tileCodes and flipped are inferred.
#include "tCellPoint.h"
#include "cSC4NetworkTool.h"

struct tTileInfo_006371E0
{
	uint32_t pieceId;
	uint8_t rotation;            // +0x04
	bool flipped;                // +0x05
};

struct cSC4NetworkPieceInfo_006371E0
{
	tTileInfo_006371E0 *GetTile(int x, int z);

	uint32_t field_0x00;
	tTileInfo_006371E0 *baseTile;                          // +0x04
	char pad_0x08[0x18 - 0x08];
	int originX, originZ;                         // +0x18
	char pad_0x20[0x4c - 0x20];
	std::vector<tCellPoint> cells;                // +0x4c
	char pad_0x58[0xb8 - 0x58];
	std::vector<uint8_t> tileCodes;               // +0xb8
	uint32_t width;                               // +0xc4
	char pad_0xc8[0xd0 - 0xc8];
	std::hash_map<uint8_t, tTileInfo_006371E0> tiles;      // +0xd0
	uint32_t networkFlags;                        // +0xe4
};

// 0x00624F00; compiled alone, this body gives the bytes of the game's copy.
inline tTileInfo_006371E0 *cSC4NetworkPieceInfo_006371E0::GetTile(int x, int z)
{
	uint32_t column = x - originX;
	if (column < width)
	{
		uint32_t index = (z - originZ) * width + column;
		if (index < tileCodes.size())
		{
			std::hash_map<uint8_t, tTileInfo_006371E0>::iterator it = tiles.find(tileCodes[index]);
			if (it != tiles.end())
				return &(*it).second;
		}
	}
	return 0;
}

extern std::hash_map<uint32_t, cSC4NetworkPieceInfo_006371E0> gPieceInfo_006371E0;   // 0x00B452B0

// 0x00625380; compiled alone, this body gives the bytes of the game's copy.
inline cSC4NetworkPieceInfo_006371E0 *GetPieceInfo_006371E0(uint32_t pieceId)
{
	std::hash_map<uint32_t, cSC4NetworkPieceInfo_006371E0>::iterator it;
	it = gPieceInfo_006371E0.find(pieceId);
	if (it == gPieceInfo_006371E0.end())
		return 0;
	return &(*it).second;
}

#pragma code_seg(".text$006371E0")
void cSC4NetworkTool::InsertIntersectionCellsIntoSolvedSet()
{
	for (std::vector<tIntersection>::iterator intersection = intersections.begin(), end = intersections.end(); intersection != end; ++intersection)
	{
		cSC4NetworkPieceInfo_006371E0 *info = GetPieceInfo_006371E0(intersection->ruleId);
		if (info)
		{
			const int32_t *origin = &intersection->x;
			uint32_t key = (origin[1] << 16) + origin[0];
			GetCellInfo(key);
			tTileInfo_006371E0 *baseTile = info->baseTile;
			for (std::vector<tCellPoint>::iterator it = info->cells.begin(), last = info->cells.end(); it != last; ++it)
			{
				cSC4NetworkCellInfo *cell = CreatePlaceholderCellInfo(origin[0] + it->x, origin[1] + it->z, networkType);
				cell->isIntersection = true;
				if (info->GetTile(it->x, it->z)->flipped)
					cell->networkFlags = info->networkFlags;
				tSolvedCell solved;
				solved.pieceId = 0;
				solved.cellKey = (cell->z << 16) + cell->x;
				solved.rotation = baseTile->rotation + (baseTile->flipped ? 0x80 : 0);
				solvedCells.push_back(solved);
			}
		}
	}
}
#pragma code_seg()
