// flags: o1
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg(".text$0096E6F4")
bool cGZDBSegmentPackedFile::DecompressRecord(uint32_t offset, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize)
{
	bool result = false;
	if (offset != 0)
	{
		uint8_t *allocated;
		uint8_t *target;
		if (size <= 0x800)
		{
			if (recordBuffer == NULL)
				recordBuffer = new uint8_t[0x800];
			allocated = NULL;
			target = (uint8_t *)recordBuffer;
		}
		else
		{
			allocated = new uint8_t[size];
			target = allocated;
		}
		if (ReadFileSpan(target, offset, size))
			result = DecompressData(target, size, decompressedData, decompressedSize);
		delete[] allocated;
	}
	return result;
}

#pragma code_seg(".text$0096EA47")
bool cGZDBSegmentPackedFile::ShouldRecordBeCompressed(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize)
{
	bool result = false;
	compressedData = NULL;
	compressedSize = 0;
	if (size >= 50 && size <= 16000000 && CompressData(data, size, compressedData, compressedSize))
	{
		if ((float)compressedSize / (float)size < 0.8f)
			result = true;
		else
		{
			delete[] compressedData;
			compressedData = NULL;
			compressedSize = 0;
		}
	}
	return result;
}

#pragma code_seg()
