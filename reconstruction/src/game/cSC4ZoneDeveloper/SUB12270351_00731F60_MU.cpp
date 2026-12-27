// cSC4ZoneDeveloper_00729F90 (00731F60): when a street is placed next to the end of another one, draws the piece that joins them.
#include "cRZAutoRefCount.h"

typedef unsigned int uint32_t;

struct SC4CellRect_00729F90 { int left, top, right, bottom; };

// network types, and the mask of the four that carry cars: 1 << 0 | 1 << 3 | 1 << 10 | 1 << 11 == 0xC09
enum
{
	kNetworkRoad = 0,
	kNetworkStreet = 3,
	kNetworkOneWayRoad = 10,
	kNetworkDirtRoad = 11
};

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cISC4Occupant_00729F90 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00729F90();
	virtual void vfn_0x10_00729F90();
	virtual void vfn_0x14_00729F90();
	virtual void vfn_0x18_00729F90();
	virtual void vfn_0x1c_00729F90();
	virtual void vfn_0x20_00729F90();
	virtual void vfn_0x24_00729F90();
	virtual void vfn_0x28_00729F90();
	virtual void GetBoundingCityCells(SC4CellRect_00729F90 *cells);   // 0x2c
};

class cISC4NetworkOccupant_00729F90 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00729F90();
	virtual void vfn_0x10_00729F90();
	virtual void vfn_0x14_00729F90();
	virtual void vfn_0x18_00729F90();
	virtual void vfn_0x1c_00729F90();
	virtual void vfn_0x20_00729F90();
	virtual void vfn_0x24_00729F90();
	virtual void vfn_0x28_00729F90();
	virtual void vfn_0x2c_00729F90();
	virtual void vfn_0x30_00729F90();
	virtual void vfn_0x34_00729F90();
	virtual void vfn_0x38_00729F90();
	virtual void vfn_0x3c_00729F90();
	virtual void vfn_0x40_00729F90();
	virtual bool vfn_0x44();
	virtual void vfn_0x48_00729F90();
	virtual void vfn_0x4c_00729F90();
	virtual void vfn_0x50_00729F90();
	virtual void vfn_0x54_00729F90();
	virtual bool IsOfType(int type);             // 0x58
	virtual void vfn_0x5c_00729F90();
	virtual void vfn_0x60_00729F90();
	virtual void vfn_0x64_00729F90();
	virtual void vfn_0x68_00729F90();
	virtual void vfn_0x6c_00729F90();
	virtual void vfn_0x70_00729F90();
	virtual void vfn_0x74_00729F90();
	virtual void vfn_0x78_00729F90();
	virtual void vfn_0x7c_00729F90();
	virtual void vfn_0x80_00729F90();
	virtual void vfn_0x84_00729F90();
	virtual void vfn_0x88_00729F90();
	virtual void vfn_0x8c_00729F90();
	virtual void vfn_0x90_00729F90();
	virtual void vfn_0x94_00729F90();
	virtual void vfn_0x98_00729F90();
	virtual void vfn_0x9c_00729F90();
	virtual void vfn_0xa0_00729F90();
	virtual void vfn_0xa4_00729F90();
	virtual void vfn_0xa8_00729F90();
	virtual void vfn_0xac_00729F90();
	virtual void vfn_0xb0_00729F90();
	virtual void vfn_0xb4_00729F90();
	virtual void vfn_0xb8_00729F90();
	virtual bool ConnectsToNeighbor(int side, int type);      // 0xbc
};

class cISC4NetworkTool_00729F90 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00729F90();
	virtual void vfn_0x10_00729F90();
	virtual void vfn_0x14_00729F90();
	virtual void vfn_0x18_00729F90();
	virtual bool PlaceNetworkOccupants(int fromX, int fromY, int toX, int toY, int, int, int, int);   // 0x1c
};

extern bool DAT_00b4b391_00729F90;   // all four types join, not only streets and dirt roads

class cSC4ZoneDeveloper_00729F90
{
public:
	void ConnectStreets(cISC4Occupant_00729F90 *occupant);
	cISC4NetworkOccupant_00729F90 *GetNetwork_00729F90(int x, int y, uint32_t types);   // 0x0072FCA0

private:
	char pad_0x00[0x44];
	cISC4NetworkTool_00729F90 *mDirtRoadTool;   // +0x44
	cISC4NetworkTool_00729F90 *mStreetTool;     // +0x48
	cISC4NetworkTool_00729F90 *mRoadTool;       // +0x4C
};

#pragma code_seg(".text$00729F90")
static __declspec(noinline) bool CanConnectTo_00729F90(cISC4NetworkOccupant_00729F90 *network)
{
	if (DAT_00b4b391_00729F90)
		return network->IsOfType(kNetworkStreet) || network->IsOfType(kNetworkDirtRoad)
			|| network->IsOfType(kNetworkOneWayRoad) || network->IsOfType(kNetworkRoad);
	return (network->IsOfType(kNetworkStreet) || network->IsOfType(kNetworkDirtRoad))
		&& !network->IsOfType(kNetworkOneWayRoad) && !network->IsOfType(kNetworkRoad);
}
#pragma code_seg()

#pragma code_seg(".text$00731F60")
void cSC4ZoneDeveloper_00729F90::ConnectStreets(cISC4Occupant_00729F90 *occupant)
{
	cRZAutoRefCount<cISC4NetworkOccupant_00729F90> network;
	if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()))
	{
		cISC4NetworkTool_00729F90 *tool;
		if (network->IsOfType(kNetworkRoad))
			tool = mRoadTool;
		else if (network->IsOfType(kNetworkOneWayRoad))
			tool = mRoadTool;
		else if (network->IsOfType(kNetworkStreet))
			tool = mStreetTool;
		else if (network->IsOfType(kNetworkDirtRoad))
			tool = mDirtRoadTool;
		else
			tool = 0;

		if (tool && !network->vfn_0x44())
		{
			SC4CellRect_00729F90 cells;
			occupant->GetBoundingCityCells(&cells);
			int x = cells.left;
			int y = cells.top;
			cISC4NetworkOccupant_00729F90 *neighbour;

			// west: join a neighbour that has one open end only, if that end points to this cell
			--x;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 0 || streetSide == 0 || roadSide == 0))
					tool->PlaceNetworkOccupants(x + 1, y, x, y, 0, 0, 1, -1);
			}

			// north: join a neighbour that has one open end only, if that end points to this cell
			++x;
			--y;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 1 || streetSide == 1 || roadSide == 1))
					tool->PlaceNetworkOccupants(x, y + 1, x, y, 0, 0, 1, -1);
			}

			// east: join a neighbour that has one open end only, if that end points to this cell
			++y;
			++x;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 2 || streetSide == 2 || roadSide == 2))
					tool->PlaceNetworkOccupants(x - 1, y, x, y, 0, 0, 1, -1);
			}

			// south: join a neighbour that has one open end only, if that end points to this cell
			--x;
			++y;
			neighbour = GetNetwork_00729F90(x, y, 0xc09);
			if (neighbour && CanConnectTo_00729F90(neighbour))
			{
				int dirtRoads = 0, streets = 0, roads = 0;
				int dirtRoadSide = -1, streetSide = -1, roadSide = -1;
				for (int side = 0; side < 4; ++side)
				{
					if (neighbour->ConnectsToNeighbor(side, kNetworkStreet))
					{
						++streets;
						streetSide = side;
					}
					else if (neighbour->ConnectsToNeighbor(side, kNetworkDirtRoad))
					{
						++dirtRoads;
						dirtRoadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkRoad))
					{
						++roads;
						roadSide = side;
					}
					else if (DAT_00b4b391_00729F90 && neighbour->ConnectsToNeighbor(side, kNetworkOneWayRoad))
					{
						++roads;
						roadSide = side;
					}
				}
				if (roads + streets + dirtRoads == 1 && (dirtRoadSide == 3 || streetSide == 3 || roadSide == 3))
					tool->PlaceNetworkOccupants(x, y - 1, x, y, 0, 0, 1, -1);
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
