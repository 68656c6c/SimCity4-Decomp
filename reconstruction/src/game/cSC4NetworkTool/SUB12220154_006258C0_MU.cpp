#include <vector>
#include <list>
#include <hash_map>
#include "cGZPersistResourceKey.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4NetworkTool.h"

struct cIGZUnknownResource_006258C0
{
	virtual void vfn_0x00_006258C0(); virtual void vfn_0x04_006258C0();
	virtual void Release();
};
struct cIGZResourceManager_006258C0
{
	virtual void vfn_0x00_006258C0(); virtual void vfn_0x04_006258C0(); virtual void vfn_0x08_006258C0();
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, cIGZUnknownResource_006258C0 **out, int a, int b);   // +0x0c
};
struct cINetworkManager_006258C0
{
	virtual void vfn_0x00_006258C0(); virtual void vfn_0x04_006258C0(); virtual void vfn_0x08_006258C0(); virtual void vfn_0x0c_006258C0(); virtual void vfn_0x10_006258C0();
	virtual void vfn_0x14_006258C0(); virtual void vfn_0x18_006258C0(); virtual void vfn_0x1c_006258C0(); virtual void vfn_0x20_006258C0(); virtual void vfn_0x24_006258C0();
	virtual void vfn_0x28_006258C0(); virtual void vfn_0x2c_006258C0(); virtual void vfn_0x30_006258C0();
	virtual uint32_t GetTextureId(int pieceId, uint8_t *rotation);    // +0x34
};

struct tPlacedTile_006258C0 { int i0x0; uint8_t rotationFlags; };

struct tIntersectionInfo_006258C0       // value of the map at 0xB452B0
{
	char pad_0x00[0x18];
	int originX, originZ;
	char pad_0x20[0xb8 - 0x20];
	std::vector<uint8_t> cells;                       // +0xb8
	uint32_t width;                                   // +0xc4
	char pad_0xc8[0xd0 - 0xc8];
	std::hash_map<uint8_t, tPlacedTile_006258C0> tiles;        // +0xd0

	tPlacedTile_006258C0 *GetTile(uint32_t dx, int dz)
	{
		if (dx < width)
		{
			uint32_t index = dz * width + dx;
			if (index < cells.size())
			{
				std::hash_map<uint8_t, tPlacedTile_006258C0>::iterator it = tiles.find(cells[index]);
				if (it != tiles.end())
					return &(*it).second;
			}
		}
		return 0;
	}
};
typedef std::hash_map<uint32_t, tIntersectionInfo_006258C0> IntersectionMap_006258C0;

extern cSC4NetworkTypeInfo gNetworkTypes_006258C0[13];         // 0xB452C8
extern const uint32_t gNetworkFlags_006258C0[13];              // 0xAA835C
extern const float gNetworkOffsets_006258C0[13];            // 0xAA83F0
extern cIGZResourceManager_006258C0 *gResourceManager_006258C0;         // 0xB43CA8
extern cISC4OccupantManager *gOccupantManager_006258C0;           // 0xB43D0C
inline cISC4OccupantManager *OccupantManager_006258C0() { return gOccupantManager_006258C0; }
extern IntersectionMap_006258C0 gIntersections_006258C0;                // 0xB452B0
cINetworkManager_006258C0 *GetNetworkManager_006258C0();                // 0x602680

inline bool HasNetwork_006258C0(const cSC4NetworkCellInfo *info, int network)
{
	return (info->networkFlags >> network) & 1;
}

__forceinline void UpdateHeights_006258C0(cSC4NetworkTool *tool, cSC4NetworkCellInfo *info)
{
	int offset = info->isRaised ? 100000 : 0;
	for (int i = 0; i < 4; ++i)
		info->heights[i] = tool->GetNetworkVertexHt(info->vertices[i] + offset);
}

#pragma code_seg(".text$006258C0")
void cSC4NetworkTool::InsertOccupantsForSolvedCells(std::vector<tSolvedCell> &cells, std::list<cISC4NetworkOccupant *> *occupants, bool previewOnly)
{
	if (isPlacing && !previewOnly)
	{
		for (std::vector<tSolvedCell>::iterator cell = cells.begin(), last = cells.end(); cell != last; ++cell)
		{
			cSC4NetworkCellInfo *info = GetCellInfo(cell->cellKey);
			if (info)
			{
				cISC4NetworkOccupant *occupant = info->occupant;
				info->isExisting = true;
				if (occupant && occupant->HasNetworkFlag(0x200000))
				{
					uint32_t value = 0;
					bool released = false;
					cIGZResourceManager_006258C0 *resources = gResourceManager_006258C0;
					for (int network = 0; network < 13; ++network)
					{
						if (info->networkFlags & gNetworkFlags_006258C0[network])
						{
							value = info->edges[network].edges;
							occupant->SetEdgeTypesFlag(network, value);
							cGZPersistResourceKey key;
							key.type = 0x6534284a;
							key.group = gNetworkTypes_006258C0[network].resourceGroup;
							key.instance = cell->pieceId;
							cIGZUnknownResource_006258C0 *resource;
							if (resources->GetResource(key, 0xa52160f5, &resource, 0, 0))
							{
								resource->Release();
								resource = 0;
								released = true;
							}
						}
					}
					uint32_t firstId, secondId;
					bool same = occupant->GetConnectionNodeEdgeTypes(firstId, secondId) && value == secondId;
					occupant->SetQuadDraw(cell->pieceId, occupant->GetConnectionPathIDOverride() ? occupant->GetRotationAndFlip() : cell->rotation);
					occupant->SetNetworkFlag(0x8000000);
					occupant->ClearNetworkFlag(0x2000000);
					occupant->ClearNetworkFlag(0x4000000);
					if (!occupant->GetConnectionPathIDOverride())
					{
						if (released)
							occupant->SetPathIDOverride(cell->pieceId);
						else
							occupant->SetPathIDOverride(0);
					}
					OccupantManager_006258C0()->RemoveOccupant(occupant->AsOccupant(), 0, 0);
					occupant->SetUsable(false);
					OccupantManager_006258C0()->InsertOccupant(occupant->AsOccupant(), 0);
					occupant->SetUsable(same);
				}
				else if (occupant && occupant->HasNetworkFlag(0x400000))
				{
					if (HasNetwork_006258C0(info, 10))
					{
						uint8_t current = occupant->GetOneWayDirections();
						uint8_t wanted = info->oneWayDirections;
						if (current != wanted)
						{
							occupant->SetOneWayDirections(wanted);
							occupant->SetUsable(false);
							occupant->SetUsable(true);
						}
					}
				}
				else
					InsertNetworkOccupant(*info, *cell, occupants);
			}
		}
	}
	else
	{
		for (std::vector<tSolvedCell>::iterator cell = cells.begin(), last = cells.end(); cell != last; ++cell)
		{
			cSC4NetworkCellInfo *info = GetCellInfo(cell->cellKey);
			if (info)
			{
				UpdateHeights_006258C0(this, info);
				if (!previewOnly)
					info->isExisting = true;
				AddCellPreview(*info, *cell);
			}
		}
		std::vector<tIntersection>::iterator placed = intersections.begin(), lastPlaced = intersections.end();
		cINetworkManager_006258C0 *manager = GetNetworkManager_006258C0();
		for (; placed != lastPlaced; ++placed)
		{
			IntersectionMap_006258C0::iterator found;
			found = gIntersections_006258C0.find(placed->ruleId);
			tIntersectionInfo_006258C0 *intersection = found == gIntersections_006258C0.end() ? 0 : &(*found).second;
			cGZPersistResourceKey key;
			key.type = 0x7ab50e44;
			key.group = 0x1abe787d;
			for (std::vector<unsigned long>::iterator cellKey = placed->cellKeys.begin(), lastKey = placed->cellKeys.end(); cellKey != lastKey; ++cellKey)
			{
				cSC4NetworkCellInfo *info = GetCellInfo(*cellKey);
				if (info)
				{
					UpdateHeights_006258C0(this, info);
					if (!previewOnly)
						info->isExisting = true;
					tPlacedTile_006258C0 *tile = intersection->GetTile(info->x - intersection->originX - placed->x, info->z - intersection->originZ - placed->z);
					if (tile && info->combinedEdges.edges)
					{
						for (int network = 0; network < 13; ++network)
						{
							if (info->edges[network].edges)
							{
								SC4Point<int32_t> pos(info->x, info->z);
								uint8_t rotation = tile->rotationFlags & 3;
								bool flip = tile->rotationFlags >> 7;
								uint32_t pieceId;
								if (SolveMultiTypeSeparation(pos, network, pieceId, rotation, flip))
								{
									key.instance = manager->GetTextureId(supportVariation + pieceId, &rotation);
									preview->AddTexturedSelection(pos, 0xff0000ff, info->heights, key, rotation, flip, gNetworkOffsets_006258C0[network], 0);
								}
								else
									preview->AddUntexturedSelection(pos, 0xff8080ff, info->heights, gNetworkOffsets_006258C0[network], 0);
							}
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
