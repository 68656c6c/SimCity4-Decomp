// flags: o1
#include "cGZDBSegmentPackedFile.h"

// one entry of the compressed set as stored in the file
struct tPackedCompressedRecord
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
	uint32_t size;
};

#pragma code_seg(".text$009718B9")
bool cGZDBSegmentPackedFile::ReadCompressedSetRecord()
{
	bool result = false;
	compressedRecords.clear();
	cGZPersistResourceKey key;
	key.type = 0xE86B1EEF;
	key.group = 0xE86B1EEF;
	key.instance = 0x286B1F03;
	uint32_t size = 0;
	size = DoReadRecord(key, NULL, size);
	if (size != (uint32_t)-1)
	{
		uint8_t *data = new uint8_t[size + 4];
		if (DoReadRecord(key, data, size))
		{
			const tPackedCompressedRecord *records = reinterpret_cast<const tPackedCompressedRecord *>(data);
			uint32_t count = size / sizeof(tPackedCompressedRecord);
			for (uint32_t i = 0; i < count; ++i)
				compressedRecords.insert(CompressedRecordMap::value_type(cGZPersistResourceKey(records[i].type, records[i].group, records[i].instance), records[i].size));
			result = true;
		}
		delete[] data;
	}
	else
		result = true;
	return result;
}
#pragma code_seg()
