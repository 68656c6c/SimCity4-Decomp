#include <vector>
#include "cISC4NetworkOccupant.h"

struct tNetworkTile_004B0B20
{
	cISC4NetworkOccupant *occupant;
	char pad_0x04[0x50];
	tNetworkTile_004B0B20 *next;                   // +0x54
};

struct tTileNode_004B0B20
{
	tTileNode_004B0B20 *next;
	unsigned int key;
	std::vector<cISC4NetworkOccupant *> occupants;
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
	inline const tTileNode_004B0B20 *FindNode(const unsigned int &key)
	{
		tTileIterator_004B0B20 found = find(key);
		return found.node;
	}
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
	cISC4NetworkOccupant *FindNetworkTile(unsigned int x, unsigned int z, int networkFlags, bool searchAll);

private:
	char pad_0x04[0xa6c];
	cTileMap_004B0B20 occupantsByTile;   // +0xa70
};

#pragma code_seg(".text$004B0B20")
cISC4NetworkOccupant *cSC4TrafficNetworkMap_004B0B20::FindNetworkTile(unsigned int x, unsigned int z, int networkFlags, bool searchAll)
{
	for (tNetworkTile_004B0B20 *tile = GetTile(x, z); tile; tile = tile->next)
	{
		cISC4NetworkOccupant *occupant = tile->occupant;
		if (occupant && occupant->HasAnyNetworkFlag(networkFlags))
			return occupant;
	}
	if (searchAll)
	{
		unsigned int key = (x << 16) | z;
		const tTileNode_004B0B20 *node = occupantsByTile.FindNode(key);
		if (node)
		{
			for (std::vector<cISC4NetworkOccupant *>::const_iterator i = node->occupants.begin(); i != node->occupants.end(); ++i)
			{
				cISC4NetworkOccupant *occupant = *i;
				if (occupant && occupant->HasAnyNetworkFlag(networkFlags))
					return occupant;
			}
		}
	}
	return 0;
}
#pragma code_seg()
