#include "cIGZOStream.h"
#include "cRZTimer.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA240")
cIGZOStream &operator<<(cIGZOStream &stream, cRZTimer &timer)
{
	uint8_t units = timer.GetUnits();
	stream.SetUint8(units);
	uint64_t elapsed;
	timer.GetElapsedTime(&elapsed);
	stream.SetUint64(elapsed);
	uint8_t isRunning = timer.IsTimerRunning();
	stream.SetUint8(isRunning);
	return stream;
}
#pragma code_seg()
