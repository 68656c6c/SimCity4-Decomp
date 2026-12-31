// flags: /O2 /G6
#include "cSC4PathInfo.h"

// The game's vector resizes through a constant reference (0x004FC6B0).
template <class T>
class tResizableVector : public std::vector<T>
{
public:
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
};

#pragma code_seg(".text$00540A00")
bool cSC4PathInfo::AddPathPoint(const cS3DVector3 &point, uint32_t pathKey)
{
	tPath newPath;
	std::pair<tPathMap::iterator, bool> result;
	result = paths.insert(tPathMap::value_type(pathKey, newPath));
	if (result.second)
	{
		tPathMap::iterator it = result.first;
		tPath &path = it->second;
		path.length = 0;
		path.flags = 0;
		static_cast<tResizableVector<cS3DVector3> &>(path.points).resize(1, point);
		isIntersection[(pathKey >> 24) & 0xf] = true;
		flags |= 2;
	}
	return result.second;
}
#pragma code_seg()
