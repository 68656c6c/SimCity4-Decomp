#include "cSC43DRender.h"

#pragma code_seg(".text$007C8630")
void cSC43DRender::StopScreenShake(uint32_t shakeID)
{
	std::list<ScreenShake>::iterator end = shakes.end();
	for (std::list<ScreenShake>::iterator it = shakes.begin(); it != end; ++it)
	{
		if (it->id == shakeID)
		{
			cSC4ShakeDescription &description = it->description;
			if (description.fadeOut == 0.0f)
			{
				shakes.erase(it);
				return;
			}
			float now;
			shakeTimer.GetElapsedTime(&now);
			float start = description.fadeOut - description.duration + now;
			if (start < it->startTime)
				it->startTime = start;
			return;
		}
	}
}
#pragma code_seg()
