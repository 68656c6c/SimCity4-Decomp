#ifndef SC4_CCLASS2A316C02_H
#define SC4_CCLASS2A316C02_H

#include "gzcom.h"

class cIGimexImage;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cGZGimexReader.
class cClass2A316C02 : public cIGZUnknown
{
public:
	cClass2A316C02();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool InitFromCodec(cIGZUnknown *x);
	virtual bool SetImage(cIGimexImage *img);
	virtual bool Attach(unsigned a, unsigned b);
	virtual bool SetMode(int mode, unsigned x);
	virtual unsigned GetFrameInfo(unsigned x);
	virtual bool Call3(unsigned a, unsigned b, unsigned c);
	virtual bool FreeBuffer(void *p);
	virtual bool EndRead();
	virtual ~cClass2A316C02() {}
	virtual void FinalRelease();

	bool OpenInner(void **out);

protected:
	cIGimexImage *image;   // +0x04
	bool opened;           // +0x08
	void *handle;          // +0x0C
	void *aux;             // +0x10
	uint32_t refCount;     // +0x14
};

#endif
