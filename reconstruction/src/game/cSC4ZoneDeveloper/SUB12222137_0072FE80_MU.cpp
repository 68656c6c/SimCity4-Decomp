#include "gzcom.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4ZoneDeveloper.h"
#include "SC4Rect.h"

class cISC4NetworkManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0072FE80(); virtual void vfn_0x10_0072FE80(); virtual void vfn_0x14_0072FE80(); virtual void vfn_0x18_0072FE80();
	virtual void vfn_0x1C_0072FE80(); virtual void vfn_0x20_0072FE80();
	virtual bool GetEdgeFlags(int x, int z, uint32_t networkMask, uint32_t *edgeFlags);   // +0x24, one byte for each edge
};

extern const uint32_t kNetworkMasks_0072FE80[];   // 0x00AB3680, 1 << network type

class cSC4ZoneDeveloper_0072FE80 : public cISC4ZoneDeveloper
{
public:
	void LayInJogStreets(const SC4Rect<int32_t> &bounds, int networkType);

private:
	cISC4NetworkOccupant *GetNetworkOccupant_0072FE80(int x, int z, uint32_t networkMask);                // 0x0072FCA0
	bool ExistsConnectionOfType(int x, int z, uint32_t networkMask, int edge, uint32_t networkType);   // 0x0072FE80
	void LayNetwork_0072FE80(int startX, int startZ, int endX, int endZ, bool jog);                       // 0x0072A2A0

	char pad_0x04[0x20];
	cISC4City *mCity;                       // +0x24
	char pad_0x28[0x1C];
	cISC4NetworkManager *mPlannedNetworks;  // +0x44
	cISC4NetworkManager *mNetworkManager;   // +0x48
	char pad_0x4C[0x99 - 0x4C];
	bool mUpdateZone;                       // +0x99
};

// The body has to be visible: cl expands it for the calls with constant arguments below and calls it in the edge loops.
#pragma code_seg(".text$0072FE80")
bool cSC4ZoneDeveloper_0072FE80::ExistsConnectionOfType(int x, int z, uint32_t networkMask, int edge, uint32_t networkType)
{
	int edgeIndex = -1;   // the network objects number the edges differently: 3 is their 0
	switch (edge)
	{
	case 3: edgeIndex = 0; break;
	case 0: edgeIndex = 1; break;
	case 1: edgeIndex = 2; break;
	case 2: edgeIndex = 3; break;
	}
	bool connected = false;
	cISC4NetworkOccupant *occupant = GetNetworkOccupant_0072FE80(x, z, networkMask);
	if (occupant && occupant->ConnectsToNeighbor(edgeIndex, networkType))
		connected = true;
	else if (!mUpdateZone && (networkMask & 0x808))
	{
		uint32_t edgeFlags;
		if (mNetworkManager->GetEdgeFlags(x, z, 8, &edgeFlags))
			connected = ((edgeFlags >> (edgeIndex * 8)) & 0xff) != 0;
		else if (mPlannedNetworks->GetEdgeFlags(x, z, 0x800, &edgeFlags))
			connected = ((edgeFlags >> (edgeIndex * 8)) & 0xff) != 0;
	}
	return connected;
}
#pragma code_seg(".text$00730D30")
void cSC4ZoneDeveloper_0072FE80::LayInJogStreets(const SC4Rect<int32_t> &bounds, int networkType)
{
	uint32_t networkMask = kNetworkMasks_0072FE80[networkType];
	if (bounds.top > 0)
	{
		int z = bounds.top - 1;
		bool singleJog = false;
		bool connected = false;
		for (int x = bounds.left; x <= bounds.right; x++)
		{
			if (ExistsNetworkOfType(x, z, networkMask))
			{
				int count = 0;
				int connectedEdge = -1;
				for (int edge = 0; edge <= 3; edge++)
				{
					if (ExistsConnectionOfType(x, z, networkMask, edge, networkType))
					{
						if (++count > 1)
							break;
						connectedEdge = edge;
					}
				}
				if (count == 1 && connectedEdge == 0)
					singleJog = true;
				if (ExistsNetworkOfType(x, z, 0x40))
				{
					if (ExistsConnectionOfType(x, z, 0x40, 3, 6) || ExistsConnectionOfType(x, z, 0x40, 1, 6))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 1))
				{
					if (ExistsConnectionOfType(x, z, 1, 3, 0) || ExistsConnectionOfType(x, z, 1, 1, 0))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x400))
				{
					if (ExistsConnectionOfType(x, z, 0x400, 3, 10) || ExistsConnectionOfType(x, z, 0x400, 1, 10))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 8))
				{
					if (ExistsConnectionOfType(x, z, 8, 3, 3) || ExistsConnectionOfType(x, z, 8, 1, 3))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x800))
				{
					if (ExistsConnectionOfType(x, z, 0x800, 3, 11) || ExistsConnectionOfType(x, z, 0x800, 1, 11))
					{
						connected = true;
						break;
					}
				}
			}
		}
		if (singleJog && !connected)
			LayNetwork_0072FE80(bounds.left, bounds.top, bounds.right, bounds.top, true);
	}
	if (bounds.bottom < mCity->CellCountZ() - 1)
	{
		int z = bounds.bottom + 1;
		bool singleJog = false;
		bool connected = false;
		for (int x = bounds.left; x <= bounds.right; x++)
		{
			if (ExistsNetworkOfType(x, z, networkMask))
			{
				int count = 0;
				int connectedEdge = -1;
				for (int edge = 0; edge <= 3; edge++)
				{
					if (ExistsConnectionOfType(x, z, networkMask, edge, networkType))
					{
						if (++count > 1)
							break;
						connectedEdge = edge;
					}
				}
				if (count == 1 && connectedEdge == 2)
					singleJog = true;
				if (ExistsNetworkOfType(x, z, 0x40))
				{
					if (ExistsConnectionOfType(x, z, 0x40, 3, 6) || ExistsConnectionOfType(x, z, 0x40, 1, 6))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 1))
				{
					if (ExistsConnectionOfType(x, z, 1, 3, 0) || ExistsConnectionOfType(x, z, 1, 1, 0))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x400))
				{
					if (ExistsConnectionOfType(x, z, 0x400, 3, 10) || ExistsConnectionOfType(x, z, 0x400, 1, 10))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 8))
				{
					if (ExistsConnectionOfType(x, z, 8, 3, 3) || ExistsConnectionOfType(x, z, 8, 1, 3))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x800))
				{
					if (ExistsConnectionOfType(x, z, 0x800, 3, 11) || ExistsConnectionOfType(x, z, 0x800, 1, 11))
					{
						connected = true;
						break;
					}
				}
			}
		}
		if (singleJog && !connected)
			LayNetwork_0072FE80(bounds.left, bounds.bottom, bounds.right, bounds.bottom, true);
	}
	if (bounds.left > 0)
	{
		int x = bounds.left - 1;
		bool singleJog = false;
		bool connected = false;
		for (int z = bounds.top; z <= bounds.bottom; z++)
		{
			if (ExistsNetworkOfType(x, z, networkMask))
			{
				int count = 0;
				int connectedEdge = -1;
				for (int edge = 0; edge <= 3; edge++)
				{
					if (ExistsConnectionOfType(x, z, networkMask, edge, networkType))
					{
						if (++count > 1)
							break;
						connectedEdge = edge;
					}
				}
				if (count == 1 && connectedEdge == 3)
					singleJog = true;
				if (ExistsNetworkOfType(x, z, 0x40))
				{
					if (ExistsConnectionOfType(x, z, 0x40, 0, 6) || ExistsConnectionOfType(x, z, 0x40, 2, 6))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 1))
				{
					if (ExistsConnectionOfType(x, z, 1, 0, 0) || ExistsConnectionOfType(x, z, 1, 2, 0))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x400))
				{
					if (ExistsConnectionOfType(x, z, 0x400, 0, 10) || ExistsConnectionOfType(x, z, 0x400, 2, 10))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 8))
				{
					if (ExistsConnectionOfType(x, z, 8, 0, 3) || ExistsConnectionOfType(x, z, 8, 2, 3))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x800))
				{
					if (ExistsConnectionOfType(x, z, 0x800, 0, 11) || ExistsConnectionOfType(x, z, 0x800, 2, 11))
					{
						connected = true;
						break;
					}
				}
			}
		}
		if (singleJog && !connected)
			LayNetwork_0072FE80(bounds.left, bounds.top, bounds.left, bounds.bottom, true);
	}
	if (bounds.right < mCity->CellCountX() - 1)
	{
		int x = bounds.right + 1;
		bool singleJog = false;
		bool connected = false;
		for (int z = bounds.top; z <= bounds.bottom; z++)
		{
			if (ExistsNetworkOfType(x, z, networkMask))
			{
				int count = 0;
				int connectedEdge = -1;
				for (int edge = 0; edge <= 3; edge++)
				{
					if (ExistsConnectionOfType(x, z, networkMask, edge, networkType))
					{
						if (++count > 1)
							break;
						connectedEdge = edge;
					}
				}
				if (count == 1 && connectedEdge == 1)
					singleJog = true;
				if (ExistsNetworkOfType(x, z, 0x40))
				{
					if (ExistsConnectionOfType(x, z, 0x40, 0, 6) || ExistsConnectionOfType(x, z, 0x40, 2, 6))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 1))
				{
					if (ExistsConnectionOfType(x, z, 1, 0, 0) || ExistsConnectionOfType(x, z, 1, 2, 0))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x400))
				{
					if (ExistsConnectionOfType(x, z, 0x400, 0, 10) || ExistsConnectionOfType(x, z, 0x400, 2, 10))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 8))
				{
					if (ExistsConnectionOfType(x, z, 8, 0, 3) || ExistsConnectionOfType(x, z, 8, 2, 3))
					{
						connected = true;
						break;
					}
				}
				if (ExistsNetworkOfType(x, z, 0x800))
				{
					if (ExistsConnectionOfType(x, z, 0x800, 0, 11) || ExistsConnectionOfType(x, z, 0x800, 2, 11))
					{
						connected = true;
						break;
					}
				}
			}
		}
		if (singleJog && !connected)
			LayNetwork_0072FE80(bounds.right, bounds.top, bounds.right, bounds.bottom, true);
	}
}
#pragma code_seg()
