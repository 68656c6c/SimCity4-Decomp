#include "cISC4NetworkOccupant.h"
#include "cSC4NetworkTool.h"

bool PiecesAreCompatible_006340D0(uint32_t first, uint32_t second);            // 0x00729EC0
extern const uint32_t gNetworkFlags_006340D0[13];                              // 0x00AA89C4

struct tTileInfo_006340D0
{
	uint32_t pieceId;
	uint8_t b0x4;
	uint8_t rotation;
	uint8_t b0x6, b0x7;
	void GetCell(int x, int z, int *cellX, int *cellZ);               // 0x00620DA0
};

struct tCellPattern_006340D0                   // vtable 0x00AA8700
{
	tCellPattern_006340D0(int x, int z, cSC4NetworkTool *tool, int network, bool anyNetwork);   // 0x00627080
	virtual void vfn_0x00_006340D0();

	uint32_t edgeFlags;               // +0x04
	std::vector<uint32_t> matches;    // +0x08
	int x, z;                         // +0x14
	cSC4NetworkTool *tool;
	int network;
	uint32_t mask;
};

class cSC4TileEvaluator
{
public:
	bool Find(const tCellPattern_006340D0 &pattern, std::vector<tTileInfo_006340D0> **tiles);   // 0x006220D0
};

typedef std::hash_set<unsigned long> CellSet_006340D0;

#pragma code_seg(".text$006340D0")
void cSC4NetworkTool::ApplyNetworkRules(CellSet_006340D0 &open, CellSet_006340D0 &targets, CellSet_006340D0 &closed, cSC4TileEvaluator *evaluator, cISC4OccupantManager *occupantManager, int32_t networkType)
{
	while (targets.size() && open.size())
	{
		CellSet_006340D0::iterator first = open.begin();
		unsigned long key = *first;
		int x = key & 0xffff;
		int z = key >> 16;
		std::vector<tTileInfo_006340D0> *tiles;
		bool solved = false;
		cSC4NetworkCellInfo *info = GetCellInfo(key);
		if (info)
		{
			tCellPattern_006340D0 pattern(x, z, this, networkType, false);
			if ((info->networkFlags & 0x1fff) == gNetworkFlags_006340D0[networkType])
			{
				bool fits = true;
				if (info->isRaised)
				{
					uint32_t firstPiece, secondPiece;
					if ((info->occupant->GetNetworkFlag() & 0x1fff) != info->networkFlags)
						fits = false;
					else if (info->occupant->GetConnectionNodeEdgeTypes(firstPiece, secondPiece))
					{
						uint32_t edges = info->edges[networkType].edges;
						if ((edges & 0xf8f8f8f8) || !PiecesAreCompatible_006340D0(firstPiece, edges) || !PiecesAreCompatible_006340D0(edges, secondPiece))
							fits = false;
					}
				}
				solved = fits && evaluator->Find(pattern, &tiles);
			}
		}
		if (!solved)
		{
			closed.insert(key);
			open.erase(first);
		}
		else
		{
			bool coversSelf = false;
			for (std::vector<tTileInfo_006340D0>::iterator tile = tiles->begin(), last = tiles->end(); tile != last; ++tile)
			{
				int cellX, cellZ;
				tile->GetCell(x, z, &cellX, &cellZ);
				if (x == cellX && z == cellZ)
					coversSelf = true;
				tSolvedCell cell;
				CellSet_006340D0::iterator found;
				cell.cellKey = (cellZ << 16) + cellX;
				found = open.find(cell.cellKey);
				if (found != open.end())
					open.erase(found);
				else
				{
					found = closed.find(cell.cellKey);
					if (found == closed.end())
						continue;
					closed.erase(found);
				}
				found = targets.find(cell.cellKey);
				// tested twice: the binary keeps the bool (setne al; test al,al); where the block is divided is not visible
				bool isTarget = found != targets.end();
				if (isTarget)
				{
					targets.erase(found);
				}
				if (isTarget)
				{
					cell.pieceId = tile->pieceId;
					cell.rotation = tile->rotation;
					cSC4NetworkCellInfo *solvedInfo = GetCellInfo(cell.cellKey);
					if (solvedInfo)
						solvedInfo->solvedIndex = solvedCells.size();
					solvedCells.push_back(cell);
				}
			}
			if (!coversSelf)
			{
				open.erase(key);
				closed.insert(key);
			}
		}
	}
}
#pragma code_seg()
