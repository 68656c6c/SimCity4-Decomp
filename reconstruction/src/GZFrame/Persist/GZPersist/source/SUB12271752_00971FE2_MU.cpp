// flags: o1
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg(".text$00971FE2")
uint32_t cGZDBSegmentPackedFile::WriteRecordRaw(const cGZPersistResourceKey &key, void *data, uint32_t size)
{
	cRZCriticalSectionHolder lock(criticalSection);
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
	{
		OpenRecordMap::iterator openRecord = openRecords.find(key);
		if (openRecord == openRecords.end())
		{
			KeyTGI recordKey(key);
			RecordIndex::iterator info = recordIndex->find(recordKey);
			if (info != recordIndex->end())
			{
				RecordDataInfo oldSpan = info->second;
				AdjustUsedCounts(key.type, key.group, false);
				SetRecordCompressed(key, false, 0);
				recordIndex->erase(info);
				FreeSpace(oldSpan.position, oldSpan.size);
				recordsChanged = true;
			}
			uint32_t offset = 0;
			if (AllocateSpace(offset, size))
			{
				RecordIndex::value_type entry(recordKey, RecordDataInfo(offset, size));
				if (WriteFileSpan(data, offset, size))
				{
					recordIndex->insert(entry);
					AdjustUsedCounts(key.type, key.group, true);
					recordsChanged = true;
					result = true;
				}
				else
					FreeSpace(offset, size);
			}
		}
	}
	return result;
}
#pragma code_seg()
