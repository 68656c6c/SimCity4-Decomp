#ifndef SC4_CSC4DEPARTMENTBUDGET_H
#define SC4_CSC4DEPARTMENTBUDGET_H

// cSC4DepartmentBudget: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZSerializable.h"
#include "cISC4DepartmentBudget.h"

class cSC4DepartmentBudget : public cISC4DepartmentBudget, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006A96C0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
