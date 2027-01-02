// flags: o1
#include "cGZDBSegmentPackedFile.h"
#include "cIGZPersistDBSerialRecord.h"

// a record of the segment, as far as it is used here (it has no header yet); the functions below follow the
// 57 slots of cIGZPersistDBSerialRecord
class cGZDBRecordPackedFile : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
public:
	virtual bool GetFieldVoid(void *data, uint32_t size, uint32_t unknown) = 0;
	virtual bool SetFieldVoid(const void *data, uint32_t size, uint32_t unknown) = 0;
	virtual void vfn_0xec() = 0;
	virtual void vfn_0xf0() = 0;
	virtual void vfn_0xf4() = 0;
	virtual void DoPostClose() = 0;
	using cIGZPersistDBSerialRecord::GetFieldVoid;
	uint8_t unknown08[0x38];
	uint32_t type;       // +0x40 (3 = write record)
};

class cGZDBWriteRecordPackedFile : public cGZDBRecordPackedFile
{
public:
	virtual bool WriteRecordToParent(uint32_t parentOffset, uint32_t size) = 0;
};

#pragma code_seg(".text$00971617")
bool cGZDBSegmentPackedFile::WriteOpenRecord(cGZDBRecordPackedFile *record, const cGZPersistResourceKey &key)
{
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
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
		uint32_t size = static_cast<cIGZPersistDBSerialRecord *>(record)->GetSize();
		if (size != 0)
		{
			if (ShouldRecordBeCompressed(key, size))
			{
				uint8_t *data = new uint8_t[size + 2];
				data[size + 1] = 0;
				data[size] = 0;
				uint32_t compressedSize = 0;
				uint8_t *compressedData = NULL;
				if (static_cast<cIGZPersistDBSerialRecord *>(record)->SeekAbsolute(0) && record->GetFieldVoid(data, size) && ShouldRecordBeCompressed(data, size, compressedData, compressedSize))
				{
					uint32_t offset = 0;
					if (AllocateSpace(offset, compressedSize))
					{
						if (WriteFileSpan(compressedData, offset, compressedSize))
						{
							RecordIndex::value_type entry(recordKey, RecordDataInfo(offset, compressedSize));
							AdjustUsedCounts(key.type, key.group, true);
							SetRecordCompressed(key, true, size);
							recordIndex->insert(entry);
							recordsChanged = true;
							result = true;
						}
						else
							FreeSpace(offset, compressedSize);
					}
					delete[] compressedData;
				}
				delete[] data;
			}
			if (!result)
			{
				uint32_t offset = 0;
				if (AllocateSpace(offset, size))
				{
					if (record->type == 3 && (result = static_cast<cGZDBWriteRecordPackedFile *>(record)->WriteRecordToParent(offset, size)))
					{
						RecordIndex::value_type entry(recordKey, RecordDataInfo(offset, size));
						recordIndex->insert(entry);
						AdjustUsedCounts(key.type, key.group, true);
						recordsChanged = true;
					}
					else
						FreeSpace(offset, size);
				}
			}
		}
		else
		{
			RecordIndex::value_type entry(recordKey, RecordDataInfo(0, 0));
			recordIndex->insert(entry);
			AdjustUsedCounts(key.type, key.group, true);
			result = true;
			recordsChanged = true;
		}
	}
	return result;
}
#pragma code_seg()
