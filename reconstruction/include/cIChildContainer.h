#ifndef SC4_CICHILDCONTAINER_H
#define SC4_CICHILDCONTAINER_H

#include "cIUnknownBase.h"

class __declspec(novtable) cIChildContainer : public cIUnknownBase
{
public:
	virtual void *GetItems() = 0;
	virtual bool Add(cIGZUnknown *child) = 0;
	virtual cIGZUnknown *FindById(uint32_t id) = 0;
	virtual cIGZUnknown *At(uint32_t index) = 0;
	virtual uint32_t ValueById(uint32_t id) = 0;
	virtual uint32_t ValueAt(uint32_t index) = 0;
	virtual void ForEach(uint32_t arg) = 0;
	virtual uint32_t Count() = 0;
	virtual bool Broadcast(uint32_t iid, uint32_t arg) = 0;
};

#endif
