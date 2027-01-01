#ifndef SC4_CIPROPERTYSTORE_H
#define SC4_CIPROPERTYSTORE_H

#include "gzcom.h"

// +4 interface
class cIPropertyStore : public cIGZUnknown
{
public:
	virtual bool SetRegisterVal(uint32_t id, uint32_t value, bool quiet) = 0;
	virtual uint32_t GetRegisterVal(uint32_t id) = 0;
	virtual void ClearRegisterVal(uint32_t id, bool quiet) = 0;
	virtual bool HasRegisterVal(uint32_t id) = 0;
	virtual bool SetRegisterFloat(uint32_t id, float value, bool quiet) = 0;
	virtual float GetRegisterFloat(uint32_t id) = 0;
};

#endif
