#ifndef SC4_CCLASSCA316C55_H
#define SC4_CCLASSCA316C55_H

#include "gzcom.h"

class cIGimexImage;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cGZGimexWriter.
class cClassCA316C55 : public cIGZUnknown
{
public:
	cClassCA316C55();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool InitFromCodec(cIGZUnknown *x);
	virtual bool SetOutput(cIGimexImage *img);
	virtual bool BeginWrite(unsigned a, unsigned b);
	virtual bool SetMode(int mode, unsigned x);
	virtual bool Call3(unsigned a, unsigned b, unsigned c);
	virtual bool EndWrite();
	virtual ~cClassCA316C55() {}
	virtual void FinalRelease();

	bool OpenInner(unsigned x);

protected:
	cIGimexImage *image;   // +0x04
	bool opened;           // +0x08
	void *aux2;            // +0x0C
	void *handle;          // +0x10
	uint32_t refCount;     // +0x14
};

#endif
