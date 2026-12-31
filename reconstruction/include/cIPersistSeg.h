#ifndef SC4_CIPERSISTSEG_H
#define SC4_CIPERSISTSEG_H

#include "gzcom.h"

// (inferred: a "hit list" of ids with a current choice; slots by use in Interpret)
class cIPersistSeg : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Add(uint32_t id) = 0;                       // +0x10
	virtual void Remove(uint32_t id) = 0;                    // +0x14
	virtual void Clear() = 0;                                // +0x18
	virtual void SetCriterion(uint32_t value) = 0;           // +0x1C
	virtual uint32_t Choose() = 0;                           // +0x20
	virtual uint32_t GetCount() = 0;                         // +0x24
	virtual void Unused10() = 0;
	virtual bool GetAt(uint32_t index, uint32_t *out) = 0;   // +0x2C
};

#endif
