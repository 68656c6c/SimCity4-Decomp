#include <vector>

class cNetworkOccupant_004B0B20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual bool IsNetworkType(int type);   // +0x24
};

struct tNetworkTile_004B0B20
{
	cNetworkOccupant_004B0B20 *occupant;
	char pad_0x04[0x50];
	tNetworkTile_004B0B20 *next;                   // +0x54
};

struct tTileNode_004B0B20
{
	tTileNode_004B0B20 *next;
	unsigned int key;
	std::vector<cNetworkOccupant_004B0B20 *> occupants;
};

struct tTileIterator_004B0B20
{
	tTileIterator_004B0B20(tTileNode_004B0B20 *node, void *map) : node(node), map(map) {}
	tTileNode_004B0B20 *node;
	void *map;
};

class cTileMap_004B0B20
{
public:
	tTileIterator_004B0B20 find(const unsigned int &key);   // 0x006F1530
};

class cSC4TrafficNetworkMap_004B0B20
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual tNetworkTile_004B0B20 *GetTile(unsigned int x, unsigned int z);   // +0x38
	cNetworkOccupant_004B0B20 *FindNetworkTile(unsigned int x, unsigned int z, int type, bool searchAll);

private:
	char pad_0x04[0xa6c];
	cTileMap_004B0B20 occupantsByTile;   // +0xa70
};

#pragma code_seg(".text$004B0B20")
cNetworkOccupant_004B0B20 *cSC4TrafficNetworkMap_004B0B20::FindNetworkTile(unsigned int x, unsigned int z, int type, bool searchAll)
{
	for (tNetworkTile_004B0B20 *tile = GetTile(x, z); tile; tile = tile->next)
	{
		cNetworkOccupant_004B0B20 *occupant = tile->occupant;
		if (occupant && occupant->IsNetworkType(type))
			return occupant;
	}
	if (searchAll)
	{
		unsigned int key = (x << 16) | z;
		const tTileNode_004B0B20 *node;
		{
			tTileIterator_004B0B20 found = occupantsByTile.find(key);
			node = found.node;
		}
		if (node)
		{
			for (std::vector<cNetworkOccupant_004B0B20 *>::const_iterator i = node->occupants.begin(); i != node->occupants.end(); ++i)
			{
				cNetworkOccupant_004B0B20 *occupant = *i;
				if (occupant && occupant->IsNetworkType(type))
					return occupant;
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4TrafficNetworkMap/PRM_004B0B20_M.cpp
// replaces-volatile: real vector iteration over the found tile
