#ifndef SC4_CSC4BUDGETSIMULATOR_H
#define SC4_CSC4BUDGETSIMULATOR_H

// cSC4BudgetSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4BudgetSimulator.h"

class cSC4BudgetSimulator : public cISC4BudgetSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0068FC80
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
