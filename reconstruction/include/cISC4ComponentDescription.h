#ifndef SC4_CISC4COMPONENTDESCRIPTION_H
#define SC4_CISC4COMPONENTDESCRIPTION_H
// cISC4ComponentDescription, from src/game/_unsorted/SUB12271815_005A3FC0_MU.cpp.
#include "gzcom.h"
#include "cIGZOStream.h"
class cIGZIStream;

// Common base of the component descriptions. Its functions are declared without `= 0` so that classes of which only the
// constructor is used do not have to repeat them.
class cISC4ComponentDescription
{
public:
	virtual uint32_t GetVersion();
	virtual void *Clone();
	virtual void Read(class cIGZIStream &stream);               // +0x08
	virtual void Write(cIGZOStream &stream);                    // +0x0c
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
