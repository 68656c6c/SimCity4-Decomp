#ifndef SC4_CISC4ADVICESUBJECT_H
#define SC4_CISC4ADVICESUBJECT_H
// cISC4AdviceSubject: 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Slot 13 is not in gzcom-dll; its table 0x00A81090 has 14 slots and 0x0040D180 is Clone. The result of slots 3, 10, 12 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZUnknown;

class cISC4AdviceSubject : public cIGZUnknown
{
public:
	virtual void SetLocation(float x, float z) = 0;   // slot 3
	virtual float GetLocationX() = 0;
	virtual float GetLocationZ() = 0;
	virtual bool HasLocation() = 0;
	virtual bool SetObject(cIGZUnknown *pObject) = 0;
	virtual cIGZUnknown *GetObject() = 0;
	virtual uint32_t GetData1() = 0;
	virtual void SetData1(uint32_t dwData) = 0;   // slot 10
	virtual uint32_t GetData2() = 0;
	virtual void SetData2(uint32_t dwData) = 0;
	virtual bool Clone(cISC4AdviceSubject **ppSubject) = 0;
};

#endif
