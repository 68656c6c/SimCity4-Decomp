#include "cSTETerrain.h"

// true when every vertex of the area (inclusive bounds) lies below sea level
#pragma code_seg(".text$00740750")
bool cSTETerrain::AreSeaVertices(const SC4Rect<int32_t> &area) const
{
	if ((unsigned int)area.left < vertexCountX && (unsigned int)area.top < vertexCountZ
		&& (unsigned int)area.right < vertexCountX && (unsigned int)area.bottom < vertexCountZ)
	{
		for (int z = area.top; z <= area.bottom; ++z)
		{
			// running index as in the integrated sibling 0x00740690
			int index = vertexCountX * z + area.left;
			for (int x = area.left; x <= area.right; ++x, ++index)
			{
				if (!(vertices[index].height < seaLevel))
					return false;
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
