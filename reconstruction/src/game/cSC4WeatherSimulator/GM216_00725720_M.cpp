#include "cSC4WeatherSimulator.h"

#pragma code_seg(".text$00725720")
bool cSC4WeatherSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x452294aa:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0xe98b2f57:
		*ppvObj = static_cast<cIGZMessageTarget *>(this); AddRef(); return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 1: case 0xc6c66245:
		*ppvObj = static_cast<cISC4WeatherSimulator *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
