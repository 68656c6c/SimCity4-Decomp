// flags: o1
#include <string.h>
#include "cGZDBSegmentPackedFile.h"

// (the compressor: ctor and dtor are out-of-line)
class cRZFastCompression3
{
public:
	cRZFastCompression3();   // 0x00A6E193
	virtual ~cRZFastCompression3();   // 0x00A6D936 (its slot is really the last one: the class derives from cIGZCompression)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool CompressData(const void *src, uint32_t srcLength, uint8_t *dest, uint32_t &destLength);
	virtual bool DecompressData(const uint8_t *src, uint32_t srcLength, void *dest, uint32_t &destLength);
	virtual uint32_t GetMaxLengthRequiredForCompressedData(uint32_t srcLength);
	virtual uint32_t GetLengthOfCompressedData(const uint8_t *src);
	virtual uint32_t GetLengthOfDecompressedData(const uint8_t *src);
	virtual void GetCompressionVersionString(cIGZString &version);
	void EnableQuickCompression(bool enable);   // 0x00A6D98F
	bool ValidateCompressedData(const uint8_t *data, uint32_t length);   // 0x00A6E14A
protected:
	uint32_t refCount;
	bool quickCompression;
};

#pragma code_seg(".text$0096E4DC")
bool __stdcall cGZDBSegmentPackedFile::CompressData(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize)
{
	bool result = false;
	bool noTarget = compressedData == NULL;
	if (size < 40000000)
	{
		cRZFastCompression3 compressor;
		if (noTarget)
		{
			try
			{
				compressedData = new uint8_t[compressedSize = compressor.GetMaxLengthRequiredForCompressedData(size)];
			}
			catch (...)
			{
				compressedData = NULL;
			}
		}
		if (compressedData != NULL)
		{
			if (size > 250000)
				compressor.EnableQuickCompression(true);
			if (compressor.CompressData(data, size, compressedData, compressedSize))
				result = true;
			else
			{
				compressedSize = 0;
				if (noTarget)
				{
					delete[] compressedData;
					compressedData = NULL;
				}
			}
		}
	}
	else if (noTarget)
	{
		try
		{
			compressedSize = size;
			compressedData = new uint8_t[size];
			memcpy(compressedData, data, size);
			result = true;
		}
		catch (...)
		{
			compressedSize = 0;
			compressedData = NULL;
		}
	}
	else if (compressedSize >= size)
	{
		compressedSize = size;
		memcpy(compressedData, data, size);
		result = true;
	}
	else
		compressedSize = 0;
	return result;
}

#pragma code_seg()
