#ifndef SC4_CSC4WEATHERSIMULATOR_H
#define SC4_CSC4WEATHERSIMULATOR_H

// cSC4WeatherSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4WeatherSimulator.h"

class cSC4WeatherSimulator : public cISC4WeatherSimulator, public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00725720
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
