// flags: o1
// cRZFastCompression3 (vtable 0x00B00A5C): destructor. The compiler adds the scalar deleting
// destructor (0x00A6DFCE, last slot of the vtable). The other methods are in RZFastCompression3.cpp and
// RZFastCompression3EH.cpp.
#include "gzcom.h"
#include "cIGZString.h"

class cIGZCompression : public cIGZUnknown
{
public:
	virtual bool CompressData(const void *src, uint32_t srcLength, uint8_t *dest, uint32_t &destLength) = 0;
	virtual bool DecompressData(const uint8_t *src, uint32_t srcLength, void *dest, uint32_t &destLength) = 0;
	virtual uint32_t GetMaxLengthRequiredForCompressedData(uint32_t srcLength) = 0;
	virtual uint32_t GetLengthOfCompressedData(const uint8_t *src) = 0;
	virtual uint32_t GetLengthOfDecompressedData(const uint8_t *src) = 0;
	virtual void GetCompressionVersionString(cIGZString &version) = 0;
};

class cRZFastCompression3 : public cIGZCompression
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool CompressData(const void *src, uint32_t srcLength, uint8_t *dest, uint32_t &destLength);
	virtual bool DecompressData(const uint8_t *src, uint32_t srcLength, void *dest, uint32_t &destLength);
	virtual uint32_t GetMaxLengthRequiredForCompressedData(uint32_t srcLength);
	virtual uint32_t GetLengthOfCompressedData(const uint8_t *src);
	virtual uint32_t GetLengthOfDecompressedData(const uint8_t *src);
	virtual void GetCompressionVersionString(cIGZString &version);
	virtual ~cRZFastCompression3();

protected:
	uint32_t refCount;       // +0x04
	bool quickCompression;   // +0x08
};

#pragma code_seg(".text$00A6D936")
cRZFastCompression3::~cRZFastCompression3()
{
}

#pragma code_seg()
// @place 00A6DFCE ??_GcRZFastCompression3@@UAEPAXI@Z
