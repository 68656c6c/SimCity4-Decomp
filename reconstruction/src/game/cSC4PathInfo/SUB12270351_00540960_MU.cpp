// flags: /O2 /G6
#include "cSC4PathInfo.h"

#pragma code_seg(".text$00540960")
cISC4PathInfo::tPath *cSC4PathInfo::NewPath(uint32_t key)
{
	tPath *path = 0;
	tPath newPath;
	newPath.length = 0;
	newPath.flags = 0;
	std::pair<tPathMap::iterator, bool> result;
	result = paths.insert(tPathMap::value_type(key, newPath));
	if (result.second)
	{
		tPathMap::iterator it = result.first;
		if (it != paths.end())
			path = &it->second;
	}
	return path;
}
#pragma code_seg()
// @place 0050BCB0 ??0?$vector@UcS3DVector3@@V?$allocator@UcS3DVector3@@@_STL@@@_STL@@QAE@ABV01@@Z
