#include "cRZURL.h"

#pragma code_seg(".text$00823660")
bool cRZURL::IsURLRelative(const cRZString &url)
{
	cRZURL parsed(url);
	return parsed.IsURLRelative();
}
#pragma code_seg()
