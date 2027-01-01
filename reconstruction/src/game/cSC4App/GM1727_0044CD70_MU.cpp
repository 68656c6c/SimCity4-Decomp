#include "cSC4App.h"

#pragma code_seg(".text$0044CD70")
// Replaces a resolution that IsStartupResolutionOK refuses by the next larger usual one, by the number of pixels;
// 1024 x 768 when there is none.
void cSC4App::FixStartupResolutionValuesIfNeeded(uint32_t &width, uint32_t &height)
{
	if (IsStartupResolutionOK(width, height)) return;
	uint32_t pixelCount = width * height;
	if (pixelCount < 800 * 600) { width = 800; height = 600; }
	else if (pixelCount < 1024 * 768) { width = 1024; height = 768; }
	else if (pixelCount < 1152 * 864) { width = 1152; height = 864; }
	else if (pixelCount < 1280 * 1024) { width = 1280; height = 1024; }
	else if (pixelCount < 1600 * 1200) { width = 1600; height = 1200; }
	else if (pixelCount < 1800 * 1440) { width = 1800; height = 1440; }
	else if (pixelCount < 2048 * 1536) { width = 2048; height = 1536; }
	else { width = 1024; height = 768; }
}
#pragma code_seg()
