#include "cSC4PathInfo.h"

#pragma code_seg(".text$005425C0")
// Copies the paths of an edge to another edge, turned around if reverse is set; returns the number of copies.
int32_t cSC4PathInfo::CopyPaths(uint8_t entry, int32_t edge, int32_t newEdge, bool reverse)
{
	int count = 0;
	tPathMap::iterator it, existing;
	for (it = paths.begin(); it != paths.end(); ++it)
	{
		uint32_t key = (*it).first;
		uint32_t type = key >> 28;
		uint8_t pathEntry = key >> 16;
		uint8_t from = key >> 8;
		uint8_t to = key;
		if (edge != 0 && edge != ((key >> 24) & 0xf))
			continue;
		if (entry != 0xff && entry != pathEntry)
			continue;
		if (reverse)
		{
			uint8_t previous = from;
			from = to;
			to = previous;
		}
		uint32_t newKey = (((((type << 4) | newEdge) << 8 | pathEntry) << 8 | from) << 8) | to;
		existing = paths.find(newKey);
		if (existing != paths.end())
			continue;
		tPath *copy = NewPath(newKey);
		if (!copy)
			continue;
		const tPath &path = (*it).second;
		copy->points.reserve(path.points.size());
		if (reverse)
		{
			for (std::vector<cS3DVector3>::const_reverse_iterator point = path.points.rbegin(); point != path.points.rend(); ++point)
				copy->points.push_back(*point);
		}
		else
		{
			for (std::vector<cS3DVector3>::const_iterator point = path.points.begin(); point != path.points.end(); ++point)
				copy->points.push_back(*point);
		}
		copy->length = path.length;
		copy->flags = path.flags;
		count++;
	}
	return count;
}
#pragma code_seg()
