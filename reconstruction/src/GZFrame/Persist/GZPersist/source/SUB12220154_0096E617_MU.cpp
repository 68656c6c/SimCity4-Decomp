// flags: o1
#include "cGZDBSegmentPackedFile.h"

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
	virtual uint32_t GetLengthOfDecompressedData(const uint8_t *src);   // 0x00A6E105
	virtual void GetCompressionVersionString(cIGZString &version);
	void EnableQuickCompression(bool enable);   // 0x00A6D98F
	bool ValidateCompressedData(const uint8_t *data, uint32_t length);   // 0x00A6E14A
protected:
	uint32_t refCount;
	bool quickCompression;
};

#pragma code_seg(".text$0096E617")
bool cGZDBSegmentPackedFile::DecompressData(const uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize)
{
	bool result = false;
	cRZFastCompression3 compressor;
	bool valid = compressor.ValidateCompressedData(data, size);
	if (valid)
	{
		bool noTarget = decompressedData == NULL;
		uint32_t realSize = compressor.GetLengthOfDecompressedData(data);
		if (noTarget)
		{
			try
			{
				decompressedSize = realSize;
				decompressedData = new uint8_t[realSize];
			}
			catch (...)
			{
				decompressedData = NULL;
			}
		}
		if (decompressedData != NULL && decompressedSize >= realSize)
		{
			if (size == 0 || decompressedSize == 0)
				result = true;
			else if (compressor.DecompressData(data, size, decompressedData, decompressedSize))
				result = true;
			else
			{
				decompressedSize = 0;
				if (noTarget)
				{
					delete[] decompressedData;
					decompressedData = NULL;
				}
			}
		}
	}
	return result;
}
#pragma code_seg()
