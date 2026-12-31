#ifndef SC4_CIPROPERTYSTORE_H
#define SC4_CIPROPERTYSTORE_H

#include "gzcom.h"

// +4 interface
class cIPropertyStore : public cIGZUnknown
{
public:
	virtual bool SetProperty(uint32_t id, uint32_t value, bool quiet) = 0;
	virtual uint32_t GetProperty(uint32_t id) = 0;
	virtual void Set05(uint32_t id, bool quiet) = 0;
	virtual bool Get06(uint32_t id) = 0;
	virtual bool SetFloatProperty(uint32_t id, float value, bool quiet) = 0;
	virtual float GetFloatProperty(uint32_t id) = 0;
};

#endif
