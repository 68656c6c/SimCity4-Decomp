#include "cISC4City.h"
#include "cSC4CitySituationManager.h"

class cISC4NetworkTile_00527D30
{
public:
	virtual void vfn_0x00_00527D30();
	virtual void vfn_0x04_00527D30();
	virtual void vfn_0x08_00527D30();
	virtual void vfn_0x0c_00527D30();
	virtual void vfn_0x10_00527D30();
	virtual void vfn_0x14_00527D30();
	virtual void vfn_0x18_00527D30();
	virtual void vfn_0x1c_00527D30();
	virtual void vfn_0x20_00527D30();
	virtual bool IsOfNetwork(int network);   // 0x24
};
struct tNetworkTileEntry_00527D30
{
	cISC4NetworkTile_00527D30 *tile;
	char pad_0x04[0x54 - 0x04];
	tNetworkTileEntry_00527D30 *next;   // 0x54
};
class cISC4NetworkTileMap_00527D30
{
public:
	virtual void vfn_0x00_00527D30();
	virtual void vfn_0x04_00527D30();
	virtual void vfn_0x08_00527D30();
	virtual void vfn_0x0c_00527D30();
	virtual void vfn_0x10_00527D30();
	virtual void vfn_0x14_00527D30();
	virtual void vfn_0x18_00527D30();
	virtual void vfn_0x1c_00527D30();
	virtual void vfn_0x20_00527D30();
	virtual void vfn_0x24_00527D30();
	virtual void vfn_0x28_00527D30();
	virtual void vfn_0x2c_00527D30();
	virtual void vfn_0x30_00527D30();
	virtual tNetworkTileEntry_00527D30 *GetTiles(int cellX, int cellZ);   // 0x34
};
extern cISC4City *DAT_00b43cec_00527D30;
extern cISC4NetworkTileMap_00527D30 *DAT_00b43d54_00527D30;
#pragma code_seg(".text$00527D30")
// steps one cell in a direction (0 to 3) and collects the cells of a network from there, at most *cellsLeft
void cSC4CitySituationManager::WalkCoverageNetwork(SC4Point<uint16_t> cell, uint8_t direction, uint32_t network, uint32_t &cellsLeft)
{
	if (cellsLeft == 0)
		return;
	switch (direction)
	{
	case 0:
		if (cell.x <= 0)
			return;
		cell.x--;
		break;
	case 1:
		if (cell.y <= 0)
			return;
		cell.y--;
		break;
	case 2:
		if (cell.x >= DAT_00b43cec_00527D30->CellCountX())
			return;
		cell.x++;
		break;
	case 3:
		if (cell.y >= DAT_00b43cec_00527D30->CellCountZ())
			return;
		cell.y++;
		break;
	}
	tNetworkTileEntry_00527D30 *entry = DAT_00b43d54_00527D30->GetTiles(cell.x, cell.y);
	while (entry && !entry->tile->IsOfNetwork(network))
		entry = entry->next;
	if (entry && coverageCells.count(cell) == 0)
	{
		coverageCells.insert(cell);
		if (--cellsLeft != 0)
		{
			for (int i = 0; i < 4; i++)
				WalkCoverageNetwork(cell, (direction + i) % 4, network, cellsLeft);
		}
	}
}
#pragma code_seg()
// @place 00525A50 ?count@?$hashtable@UtNetworkCell_00527D30@@U1@UtNetworkCellHash_00527D30@@U?$_Identity@UtNetworkCell_00527D30@@@_STL@@U?$equal_to@UtNetworkCell_00527D30@@@4@V?$allocator@UtNetworkCell_00527D30@@@4@@_STL@@QBEIABUtNetworkCell_00527D30@@@Z
