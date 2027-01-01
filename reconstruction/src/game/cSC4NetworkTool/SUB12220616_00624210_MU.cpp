#include "cISC4NetworkOccupant.h"
#include "cISTETerrain.h"
#include "cSC4NetworkTool.h"

// The four classes of occupants; only their sizes, operator new and constructors are used here. cISC4NetworkOccupant is their first base.
struct cSC4NetworkOccupant_00624210
{
	cSC4NetworkOccupant_00624210(int i);                                       // 0x0061BDD0
	static void *operator new(unsigned int size);                     // 0x00619E90
	char pad_0x00[0x180];
};
struct cSC4NetworkOccupantWithPreBuiltModel_00624210
{
	cSC4NetworkOccupantWithPreBuiltModel_00624210(int i);                      // 0x0061E1A0
	static void *operator new(unsigned int size);                     // 0x0061D200
	char pad_0x00[0x1d8];
};
struct cSC4NetworkBridgeOccupant_00624210
{
	cSC4NetworkBridgeOccupant_00624210(int i);                                 // 0x00605160
	static void *operator new(unsigned int size);                     // 0x00605040
	char pad_0x00[0x1f0];
};
struct cSC4NetworkTunnelOccupant_00624210
{
	cSC4NetworkTunnelOccupant_00624210(int i);                                 // 0x006476F0
	static void *operator new(unsigned int size);                     // 0x00647230
	char pad_0x00[0x1e0];
};
struct cISC4PreBuiltModel_00624210 : cIGZUnknown { void Recompute(); };        // 0x0061D230
enum
{
	kPreBuiltModelType = 0x49c1a034,                                  // also the interface asked for below
	kBridgeType = 0x49cc1bcd,
	kTunnelType = 0x8a4bd52b
};
extern const uint32_t gNetworkFlags_00624210[13];                              // 0x00AA835C
#pragma code_seg(".text$00624210")
void cSC4NetworkTool::CreateNetworkOccupant(cSC4NetworkCellInfo *cell, cISC4NetworkOccupant **out, float (*vertices)[3], uint32_t occupantClass)
{
	float cellSize = terrain->CellWidth();
	vertices[0][0] = (float)(uint32_t)cell->x * cellSize;
	vertices[0][2] = (float)(uint32_t)cell->z * cellSize;
	vertices[0][1] = cell->heights[0];
	vertices[1][0] = vertices[0][0];
	vertices[1][2] = vertices[0][2] + cellSize;
	vertices[1][1] = cell->heights[1];
	vertices[2][0] = vertices[0][0] + cellSize;
	vertices[2][2] = vertices[1][2];
	vertices[2][1] = cell->heights[2];
	vertices[3][0] = vertices[2][0];
	vertices[3][2] = vertices[0][2];
	vertices[3][1] = cell->heights[3];
	// Not set for any other type: the original then reads the variable's stack home,
	// which is the slot of the occupantClass parameter.
	cISC4NetworkOccupant *occupant;
	if (occupantClass != 0)
	{
		switch (occupantClass)
		{
		case kTunnelType:
			occupant = reinterpret_cast<cISC4NetworkOccupant *>(new cSC4NetworkTunnelOccupant_00624210(1));
			break;
		case kBridgeType:
			occupant = reinterpret_cast<cISC4NetworkOccupant *>(new cSC4NetworkBridgeOccupant_00624210(1));
			break;
		case kPreBuiltModelType:
			occupant = reinterpret_cast<cISC4NetworkOccupant *>(new cSC4NetworkOccupantWithPreBuiltModel_00624210(1));
			break;
		}
	}
	else
	{
		occupant = reinterpret_cast<cISC4NetworkOccupant *>(new cSC4NetworkOccupant_00624210(1));
	}
	*out = occupant;
	occupant->AddRef();
	if (isPlacing)
	{
		cell->occupant = *out;
		occupant->SetNetworkFlag(cell->networkFlags);
	}
	else
	{
		occupant->SetNetworkFlag(cell->networkFlags & 0xc0000);
	}
	occupant->Init(vertices[0]);
	if (isPlacing)
		occupant->ClearNetworkFlag(0x80000000);
	else
		occupant->SetNetworkFlag(0x80000000);
	cRZAutoRefCount<cISC4PreBuiltModel_00624210> preBuilt;
	if (occupant->QueryInterface(kPreBuiltModelType, preBuilt.AsPPVoid()))
		preBuilt->Recompute();
	if (occupantClass != kTunnelType)
	{
		occupant->SetNetworkFlag(0x4000);
	}
	else
	{
		occupant->SetNetworkFlag(0x10000000);
		occupant->ClearNetworkFlag(0x4000);
	}
	if (isPlacing)
	{
		for (int i = 0; i < 13; ++i)
		{
			if (cell->networkFlags & gNetworkFlags_00624210[i])
				occupant->SetEdgeTypesFlag(i, cell->edges[i].edges);
		}
		occupant->SetOneWayDirections(cell->oneWayDirections);
	}
	occupant->SetCostOfDemolition(placementParams.demolitionCost);
}
#pragma code_seg()
