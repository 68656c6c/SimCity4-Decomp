#include "cIGZIStream.h"
#include "cRZTimer.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA1C0")
cIGZIStream &operator>>(cIGZIStream &stream, cRZTimer &timer)
{
	timer.Reset();
	uint8_t units;
	stream.GetUint8(units);
	timer.SetUnits(units);
	uint64_t elapsed;
	stream.GetUint64(elapsed);
	timer.SetElapsedTime(elapsed);
	uint8_t isRunning;
	stream.GetUint8(isRunning);
	if (isRunning)
		timer.Start();
	else
		timer.Stop();
	return stream;
}
#pragma code_seg()
