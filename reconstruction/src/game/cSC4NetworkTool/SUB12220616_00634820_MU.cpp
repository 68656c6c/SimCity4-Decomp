#include <vector>
#include <map>
#include <hash_set>
#include <algorithm>
#include "cSC4NetworkTool.h"
struct tPlacedPiece_00634820 { uint32_t pieceId; uint8_t rotation; };
struct EdgePair_00634820
{
	uint32_t first, second;
	EdgePair_00634820(uint32_t a, uint32_t b) : first(a), second(b) {}
	bool operator==(const EdgePair_00634820 &other) const { return first == other.first && second == other.second; }
};
struct EdgePairHash_00634820 { size_t operator()(const EdgePair_00634820 &edges) const { return edges.second + edges.first * 2; } };
// Hash table of the pieces of one pair of network types, written out because the library's
// find stays a call here (tested with std::hash_map); the original has the search expanded.
struct tPieceNode_00634820 { tPieceNode_00634820 *next; EdgePair_00634820 edges; tPlacedPiece_00634820 piece; };
struct PieceTable_00634820
{
	EdgePairHash_00634820 hash;
	std::vector<tPieceNode_00634820 *> buckets;                                // +0x04
	uint32_t count;                                                   // +0x10
	__forceinline tPieceNode_00634820 *Find(const EdgePair_00634820 &edges) const
	{
		tPieceNode_00634820 *node;
		for (node = buckets[hash(edges) % buckets.size()]; node && !(node->edges == edges); node = node->next)
			;
		return node;
	}
};
typedef std::pair<int, int> NetworkPair_00634820;
typedef std::map<NetworkPair_00634820, PieceTable_00634820> IntersectionTable_00634820;
extern IntersectionTable_00634820 gIntersectionPieces_00634820;                         // 0x00B460DC
extern cSC4NetworkTypeInfo gNetworkTypes_00634820[13];                            // 0x00B452C8
extern const uint32_t gNetworkFlags_00634820[13];                              // 0x00AA89C4
extern const int gNetworkPriority_00634820[13];                                // 0x00AA8A18
int FirstNetworkType_00634820(uint32_t networkFlags);                          // 0x00623E60
enum { kRailTypes = 0x304, kCornerTypes = 0x849, kCornerNetwork = 10 };
typedef std::hash_set<unsigned long> CellSet_00634820;

// codegen-only: __forceinline on the helpers below, on the piece table's Find and on
// AddSolution_00634820, because plain inline leaves calls (tested); the original has them expanded.
// Type a gives way to type b: lower priority, or equal priority and only b is the type being built.
__forceinline bool GivesWay_00634820(int a, int b, int network)
{
	return gNetworkPriority_00634820[a] < gNetworkPriority_00634820[b]
		|| (gNetworkPriority_00634820[a] == gNetworkPriority_00634820[b] && a != network && b == network);
}
// The used sides of a are the same in b.
__forceinline bool EdgesCoincide_00634820(uint32_t a, uint32_t b)
{
	uint32_t used = (((a >> 1) | a) & 0x01010101) * 3;
	return ((b ^ a) & used) == 0;
}
__forceinline uint8_t UsedSides_00634820(uint32_t edges)
{
	return (uint8_t)(((((edges & 0x03030303) + 0x03030303) & 0x04040404) * 0xc30c30) >> 24);
}
__forceinline void AddSolution_00634820(cSC4NetworkTool *tool, cSC4NetworkCellInfo *info, unsigned long key, const tPlacedPiece_00634820 &piece, uint32_t flags, std::vector<uint32_t> &solved)
{
	tSolvedCell solution;
	solution.rotation = piece.rotation;
	solution.cellKey = key;
	solution.pieceId = piece.pieceId;
	info->solvedIndex = tool->solvedCells.size();
	tool->solvedCells.push_back(solution);
	solved.push_back(key);
	cSC4NetworkTool::tChangedCell changed = { key & 0xffff, key >> 16, flags };
	tool->changedCells.push_back(changed);
}

#pragma code_seg(".text$00634820")
void cSC4NetworkTool::SolveMultiTypeIntersections(const CellSet_00634820 &cells, std::vector<uint32_t> &solved, int32_t network)
{
	for (CellSet_00634820::const_iterator cell = cells.begin(); cell != cells.end(); ++cell)
	{
		unsigned long key = *cell;
		cSC4NetworkCellInfo *info = GetCellInfo(key);
		uint32_t flags = info->networkFlags;
		uint32_t others = (flags - 1) & flags;
		uint32_t firstFlag = others ^ flags;
		while (others)
		{
			int first = FirstNetworkType_00634820(firstFlag);
			uint32_t more = (others - 1) & others;
			if (more)
				others ^= more;
			int second = FirstNetworkType_00634820(others);
			if (more)
			{
				int types[3];
				uint32_t edges[3];
				types[0] = first;
				types[1] = second;
				types[2] = FirstNetworkType_00634820(more);
				edges[0] = info->edges[types[0]].edges;
				edges[1] = info->edges[types[1]].edges;
				edges[2] = info->edges[types[2]].edges;
				int i, j, type;
				for (i = 0; i < 3; ++i)
				{
					type = types[i];
					for (j = 0; j < 3; ++j)
					{
						int other = types[j];
						if (GivesWay_00634820(type, other, network) && EdgesCoincide_00634820(edges[i], edges[j])
							&& !(gNetworkFlags_00634820[type] & kRailTypes) == !(gNetworkFlags_00634820[other] & kRailTypes))
							goto remove;
					}
				}
				break;
			remove:
				info->networkFlags &= ~gNetworkFlags_00634820[type];
				info->edges[type].edges = 0;
				info->RecomputeEdgesFromAllTypes();
				if (type == kCornerNetwork)
					info->oneWayDirections = 0;
				flags = info->networkFlags;
				others = (flags - 1) & flags;
				firstFlag = others ^ flags;
				continue;
			}
			if (info->isRaised)
				break;
			if (GivesWay_00634820(first, second, network))
			{
				std::swap(first, second);
				std::swap(firstFlag, others);
			}
			uint32_t firstEdges = info->edges[first].edges;
			uint32_t secondEdges = info->edges[second].edges;
			if (EdgesCoincide_00634820(secondEdges, firstEdges))
			{
				if (gNetworkTypes_00634820[first].crossableNetworks & (1 << second))
				{
					info->edges[second].edges = 0;
					info->RecomputeEdgesFromAllTypes();
					info->networkFlags = firstFlag;
					if (second == kCornerNetwork)
						info->oneWayDirections = 0;
				}
				break;
			}
			if (!(firstFlag & kRailTypes) == !(others & kRailTypes))
			{
				if ((firstEdges & 3) == (secondEdges & 3) && (secondEdges & 3))
					secondEdges &= 0xffffff00;
				if ((firstEdges & 0x300) == (secondEdges & 0x300) && (secondEdges & 0x300))
					secondEdges &= 0xffff00ff;
				if ((firstEdges & 0x30000) == (secondEdges & 0x30000) && (secondEdges & 0x30000))
					secondEdges &= 0xff00ffff;
				if ((firstEdges & 0x3000000) == (secondEdges & 0x3000000) && (secondEdges & 0x3000000))
					secondEdges &= 0x00ffffff;
				info->edges[second].edges = secondEdges;
				info->RecomputeEdgesFromAllTypes();
				if (second == kCornerNetwork)
					info->oneWayDirections &= UsedSides_00634820(secondEdges);
			}
			uint32_t blocked = 0;
			for (int type = 0; type < 13; ++type)
			{
				if (gNetworkFlags_00634820[type] & kCornerTypes)
					blocked |= info->edges[type].edges;
			}
			info->oneWayDirections &= ~UsedSides_00634820(blocked);
			IntersectionTable_00634820::iterator table = first < second ? gIntersectionPieces_00634820.find(NetworkPair_00634820(first, second)) : gIntersectionPieces_00634820.find(NetworkPair_00634820(second, first));
			if (table != gIntersectionPieces_00634820.end())
			{
				uint32_t lowEdges = first < second ? firstEdges : secondEdges;
				uint32_t highEdges = first < second ? secondEdges : firstEdges;
				tPieceNode_00634820 *piece = table->second.Find(EdgePair_00634820(lowEdges, highEdges));
				if (piece)
					AddSolution_00634820(this, info, key, piece->piece, flags, solved);
			}
			break;
		}
	}
}
#pragma code_seg()
