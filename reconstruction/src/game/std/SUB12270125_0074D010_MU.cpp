#include <math.h>
#include <set>
#include "cISC4App.h"
#include "cISC4Region.h"
#include "cISC4RegionalCity.h"
#include "cSTETerrain.h"

#pragma intrinsic(fabs)

extern cISC4App *DAT_00b43c94_0074D010;

void GetCityVertexRect_0074D010(cISC4RegionalCity *city, SC4Rect<int32_t> *vertices);   // 0x007420F0

// The cities of the region by region cell; names inferred from the use below.
extern float kDefaultHeightFactor_00B0D5E8_0074D010;
extern float kMaxHeightDifference_00B0D680_0074D010;
extern const int32_t kEdgeStepX_00AB3EE0_0074D010[4];
extern const int32_t kEdgeStepZ_00AB3ED0_0074D010[4];


#pragma code_seg(".text$0074D010")
// Collects the heights the neighbour cities want at the edges of this city, then drops the vertices that have them already.
void cSTETerrain::ComputeEdgeVerticesToReconcile(std::map<int32_t, float> &heights, bool useDefault)
{
	std::set<cISC4RegionalCity *> visited;
	cISC4Region *region = DAT_00b43c94_0074D010->GetRegion();
	if (!region)
		return;
	SC4Rect<int32_t> regionBounds;
	region->GetBoundingRect(&regionBounds);
	cISC4RegionalCity *city = DAT_00b43c94_0074D010->GetRegionalCity();
	SC4Rect<int32_t> vertexRect;
	GetCityVertexRect_0074D010(city, &vertexRect);
	int32_t cityX, cityZ, sizeX, sizeZ;
	city->GetPosition(cityX, cityZ);
	city->GetCitySize(sizeX, sizeZ);
	float height = region->GetBaseTerrainHeight();                           // own value on the x87 stack, dropped after the product
	float defaultHeight = kDefaultHeightFactor_00B0D5E8_0074D010 * height;
	for (int32_t side = 0; side < 4; side++)
	{
		int32_t x, z, count;
		if (side != 0 && side != 2)
		{
			count = sizeX;
			x = cityX;
			if (side == 1)
				z = cityZ - 1;
			else
				z = cityZ + sizeZ;
		}
		else
		{
			count = sizeZ;
			z = cityZ;
			if (side == 0)
				x = cityX - 1;
			else
				x = cityX + sizeX;
		}
		if (regionBounds.Contains(x, z))
		{
			for (int32_t i = 0; i < count; i++)
			{
				cISC4RegionalCity **neighbor = reinterpret_cast<cISC4RegionalCity **>(region->GetCity(x, z));
				if (neighbor && *neighbor)
				{
					cISC4RegionalCity *neighborCity = *neighbor;
					std::set<cISC4RegionalCity *>::iterator it = visited.lower_bound(neighborCity);
					if (it == visited.end() || neighborCity < *it)
					{
						visited.insert(neighborCity);
						ComputeMaxHeightsForEdgeVertices(side, vertexRect, neighborCity, heights);
					}
				}
				else if (useDefault)
					UpdateMaxHeightsForEdgeVerticesAssumingDefaultNeighborHt(side, cityX, cityZ, x, z, defaultHeight, heights);
				x += kEdgeStepX_00AB3EE0_0074D010[side];
				z += kEdgeStepZ_00AB3ED0_0074D010[side];
			}
		}
	}
	std::vector<uint32_t> closeVertices;
	std::vector<uint32_t> equalVertices;
	// the end is read once and kept
	for (std::map<int32_t, float>::iterator it = heights.begin(), last = heights.end(); it != last; ++it)
	{
		int32_t vertex = it->first;
		if (vertices[vertex].height == it->second)
		{
			equalVertices.push_back(vertex);
			closeVertices.push_back(vertex);
		}
		else if (fabs(vertices[vertex].height - it->second) <= kMaxHeightDifference_00B0D680_0074D010)
			closeVertices.push_back(vertex);
	}
	if (closeVertices.size() == heights.size())
		heights.clear();
	else
	{
		for (std::vector<uint32_t>::iterator it = equalVertices.begin(); it != equalVertices.end(); ++it)
			heights.erase(heights.lower_bound(*it), heights.upper_bound(*it));
	}
}
#pragma code_seg()
