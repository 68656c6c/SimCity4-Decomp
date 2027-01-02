// flags: o1
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg(".text$00971587")
void cGZDBSegmentPackedFile::SetRecordCompressed(const cGZPersistResourceKey &key, bool compressed, uint32_t size)
{
	cRZCriticalSectionHolder lock(criticalSection);
	CompressedRecordMap::iterator it = compressedRecords.find(key);
	bool found = it != compressedRecords.end();
	if (compressed)
	{
		if (found)
			it->second = size;
		else
		{
			compressedRecords.insert(CompressedRecordMap::value_type(key, size));
			compressedRecordsChanged = true;
		}
	}
	else if (found)
	{
		compressedRecords.erase(key);
		compressedRecordsChanged = true;
	}
}
#pragma code_seg()
