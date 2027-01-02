#include "cSC4ModelMaker.h"

// rounds down, at least minimum cells
#define SET_LOAD_RADIUS(index, value, minimum) \
	{ \
		float number = (value); \
		float biased = (number - 0.5f) + 12582912.0f; \
		int32_t cells = *(int32_t *)&biased - 0x4b400000; \
		if (number == (float)(cells + 1)) \
			cells = cells + 1; \
		loadRadius[index] = cells; \
		if (cells < minimum) \
			loadRadius[index] = minimum; \
	}

// The constructor is that of cFileVersionInfo (cFileVersionInfo.h); the functions and the size are only what this source shows.
class cFileVersionInfoE
{
public:
	cFileVersionInfoE();   // 0x008915C1
	~cFileVersionInfoE();
	bool GetPhysicalMemoryMB(uint32_t *total, uint32_t *available);   // 0x0089157C

	char pad_0x00[0x22];
};

#pragma code_seg(".text$0048EB50")
void cSC4ModelMaker::DetermineLoadRadiusAroundVisibleArea()
{
	cFileVersionInfoE systemInfo;
	struct { uint32_t total, available; } memory;
	memory.total = 0;
	memory.available = 0;
	if (systemInfo.GetPhysicalMemoryMB(&memory.total, &memory.available))
	{
		float size = (float)memory.total;
		SET_LOAD_RADIUS(0, size * 0.5f, 8)
		SET_LOAD_RADIUS(1, size * 0.25f, 8)
		SET_LOAD_RADIUS(2, size * 0.125f, 6)
		SET_LOAD_RADIUS(3, size * 0.0625f, 6)
		SET_LOAD_RADIUS(4, size * 0.03125f, 6)
	}
}
#pragma code_seg()
