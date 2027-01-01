
#include <hash_map>
#include "cSC4NetworkTool.h"

struct cCell_0062C3A0
{
	int x, z;
};
struct cIntersectionPiece_0062C3A0
{
	int id;              // 0x00
	uint8_t rotation;    // 0x04
};

// (names from the matched reader of the rules, 0x006416B0; members seen here only)
class IntersectionRule_0062C3A0
{
public:
	IntersectionRule_0062C3A0();
	IntersectionRule_0062C3A0(const IntersectionRule_0062C3A0 &src);
	~IntersectionRule_0062C3A0();
	cIntersectionPiece_0062C3A0 *GetPiece(int x, int z);   // 0x00624F00

	char pad_0x00[0x4c];
	std::vector<cCell_0062C3A0> cells;                     // 0x4c
	char pad_0x58[0xc8 - 0x58];
	int firstPieceID;                             // 0xc8
	int firstModelID;                             // 0xcc, 0 = none
	char pad_0xd0[0xfc - 0xd0];
};

extern std::hash_map<unsigned long, IntersectionRule_0062C3A0> gIntersectionRules_0062C3A0;   // 0x00B452B0

#pragma code_seg(".text$0062C3A0")
void cSC4NetworkTool::InsertHighwayIntersection(int32_t x, int32_t z, unsigned long ruleId, std::list<cISC4NetworkOccupant *> *occupants, bool build, bool commit)
{
	IntersectionRule_0062C3A0 &rule = gIntersectionRules_0062C3A0[ruleId];
	bool wasPlacing = isPlacing;
	isPlacing = build;
	if (build)
	{
		for (std::vector<cCell_0062C3A0>::iterator it = rule.cells.begin(), end = rule.cells.end(); it != end; ++it)
		{
			int cellX = it->x + x;
			int cellZ = it->z + z;
			cSC4NetworkCellInfo *cell = GetCellInfo((cellZ << 16) + cellX);
			if (cell)
			{
				cIntersectionPiece_0062C3A0 *piece = rule.GetPiece(cellX - x, cellZ - z);
				if (piece)
					InsertHighwayIntersectionPiece(cell, occupants, commit, rule.firstPieceID + piece->id, piece->rotation, x, z,
					           rule.firstModelID ? piece->id + rule.firstModelID : 0);
			}
		}
	}
	isPlacing = wasPlacing;
}
#pragma code_seg()
