#ifndef SC4_CSC4ORDINANCESIMULATOR_H
#define SC4_CSC4ORDINANCESIMULATOR_H

// cSC4OrdinanceSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4OrdinanceSimulator.h"

class cSC4OrdinanceSimulator : public cISC4OrdinanceSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0080D340
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
