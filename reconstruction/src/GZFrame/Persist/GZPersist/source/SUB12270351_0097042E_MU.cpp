// flags: o1
#include "cGZDBSegmentPackedFile.h"
#include "cIGZPersistDBSerialRecord.h"

// the segment's record, as far as it is used here (it has no header yet)
class cGZDBRecordPackedFile : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
};

#pragma code_seg(".text$0097042E")
uint32_t cGZDBSegmentPackedFile::DoGetRecordSize(const cGZPersistResourceKey &key)
{
	int32_t result = -1;
	if (openFlags & 3)
	{
		if (openFlags & 2)
		{
			OpenRecordMap::iterator it = openRecords.find(key);
			if (it != openRecords.end())
			{
				cGZDBRecordPackedFile *record = it->second;
				result = static_cast<cIGZPersistDBSerialRecord *>(record)->GetSize();
			}
		}
		if (result == -1)
		{
			if (GetRecordCompressed(key))
				result = GetCompressedValue(key);
			else
			{
				RecordIndex::iterator info = recordIndex->find(key);
				if (info != recordIndex->end())
					result = info->second.size;
			}
		}
	}
	return result;
}
#pragma code_seg()
