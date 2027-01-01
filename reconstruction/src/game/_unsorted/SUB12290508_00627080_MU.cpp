#include "cSC4NetworkTool.h"

extern uint32_t DAT_00aa835c_00627080[];                      // flag bits of each of the 13 networks

// flags of the four edges of a cell
struct tEdgeFlags_00627080
{
	uint32_t bits;

	tEdgeFlags_00627080() : bits(0) {}
	tEdgeFlags_00627080 &operator=(uint32_t newBits) { bits = newBits; return *this; }
};

struct tPatternBase_00627080
{
	tEdgeFlags_00627080 edgeFlags;                            // +0x04 in tCellPattern
	std::vector<uint32_t> matches;                   // +0x08
};

struct tCellPattern_00627080 : tPatternBase_00627080                   // vtable 0x00AA8700, class as in 0x006340D0
{
	tCellPattern_00627080(int cellX, int cellZ, cSC4NetworkTool *owner, int type, bool anyNetwork);
	virtual void vfn_0x00();

	int x, z;                                        // +0x14
	cSC4NetworkTool *tool;                           // +0x1c
	int network;                                     // +0x20
	uint32_t mask;                                   // +0x24, flags of the other networks
};

// Pattern of the network edges in one cell. The mask stays empty when any network will do.
#pragma code_seg(".text$00627080")
tCellPattern_00627080::tCellPattern_00627080(int cellX, int cellZ, cSC4NetworkTool *owner, int type, bool anyNetwork)
	: x(cellX), z(cellZ), tool(owner), network(type), mask(anyNetwork ? 0 : DAT_00aa835c_00627080[type] ^ 0x1fff)
{
	edgeFlags = 0;
	cSC4NetworkCellInfo *cell = tool->GetCellInfo(cellX + (cellZ << 16));
	if (cell)
		edgeFlags = cell->edges[network].edges;
}
#pragma code_seg()
