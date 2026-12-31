#ifndef SC4_CGZPERSISTRESOURCEFACTORY_H
#define SC4_CGZPERSISTRESOURCEFACTORY_H

#include "gzcom.h"

// the shared base at +4
class cGZPersistResourceFactory : public cIGZUnknown
{
public:
	cGZPersistResourceFactory();   // 0x0097564D
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual ~cGZPersistResourceFactory();   // 0x00975428
	virtual void Unknown08();
	virtual void Unknown09() = 0;
	virtual void Unknown10() = 0;
	virtual void Unknown11() = 0;
protected:
	uint8_t data[0x10 - 4];
};

#endif
