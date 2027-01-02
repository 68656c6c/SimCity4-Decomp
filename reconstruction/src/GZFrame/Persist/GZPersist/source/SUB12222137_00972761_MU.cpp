// flags: o1
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg(".text$00972761")
bool cGZDBSegmentPackedFile::ReadIndexRecord()
{
	bool result = false;
	if (header.indexEntryCount != 0)
	{
		if (file.SeekToPosition(fileStartingOffset + header.indexRecordOffset) == fileStartingOffset + header.indexRecordOffset)
		{
			RecordIndex::value_type *entries = new RecordIndex::value_type[header.indexEntryCount];
			if (file.Read(entries, header.indexEntryCount * sizeof(RecordIndex::value_type)))
			{
				// (a loop over the instance field that stores nothing is left in the original: presumably the byte
				// swap that other platforms do here)
				for (uint32_t j = 0; j < header.indexEntryCount; ++j)
					const_cast<KeyTGI &>(entries[j].first).instance = entries[j].first.instance;
				if (!recordIndex)
					recordIndex = new RecordIndex;
				for (uint32_t i = 0; i < header.indexEntryCount; ++i)
				{
					recordIndex->insert(RecordIndex::value_type(entries[i].first, entries[i].second));
					AdjustUsedCounts(entries[i].first.type, entries[i].first.group, true);
				}
				if (VerifyIndexRecordIntegrity())
				{
					recordsChanged = false;
					result = true;
				}
			}
			delete[] entries;
		}
	}
	else
	{
		result = true;
		if (!recordIndex)
			recordIndex = new RecordIndex;
	}
	return result;
}

#pragma code_seg()
