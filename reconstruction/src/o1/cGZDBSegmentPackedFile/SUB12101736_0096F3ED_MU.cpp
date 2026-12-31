// flags: o1
#include "cGZDBSegmentPackedFile.h"
#include "cIGZPersistDBSerialRecord.h"

// the segment's record, as far as it is used here (it has no header yet)
class cGZDBRecordPackedFile : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
};

#pragma code_seg(".text$0096F3ED")
bool cGZDBSegmentPackedFile::DoAbortRecord(cIGZPersistDBRecord *record)
{
	bool result = false;
	if (openFlags & 3)
	{
		cGZPersistResourceKey key(record->GetKey());
		OpenRecordMap::iterator it = openRecords.find(key);
		while (it != openRecords.end())
		{
			OpenRecordMap::value_type &entry = *it;
			if (!(entry.first == key))
				break;
			cGZDBRecordPackedFile *openRecord = entry.second;
			if (static_cast<cIGZPersistDBRecord *>(openRecord) == record)
			{
				ReleaseOpenRecord(openRecord);
				static_cast<cIGZPersistDBSerialRecord *>(openRecord)->Release();
				openRecords.erase(it);
				result = true;
				break;
			}
			++it;
		}
	}
	return result;
}

#pragma code_seg()
