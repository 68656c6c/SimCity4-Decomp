#ifndef SC4_CGZPERSISTRESOURCE_H
#define SC4_CGZPERSISTRESOURCE_H

#include "gzcom.h"

class cIGZIStream;
class cIGZOStream;

class cGZPersistResource   // framework base (+0xC, vtable 0xA87590); 0x14 bytes
{
public:
	cGZPersistResource();   // 0x005FF100
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void S3();
	virtual void S4();
	virtual void S5();
	virtual void S6();
	virtual void S7();
	virtual void S8();
	virtual void S9();
	virtual void S10();
	virtual void S11();
	virtual void S12();
	virtual void S13();
	virtual void S14();
	virtual void S15();
	virtual void S16();
	virtual void S17();
	virtual void S18();
	virtual void S19();
	virtual void S20();
	virtual void S21();
	virtual ~cGZPersistResource();
	virtual bool Write(cIGZOStream &s);
	virtual bool Read(cIGZIStream &s);
	uint32_t pad[4];
};

#endif
