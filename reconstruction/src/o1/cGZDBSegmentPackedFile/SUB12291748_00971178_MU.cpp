// flags: o1
#include "cGZDBSegmentPackedFile.h"

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool gRecPool;   // 0x00B17A14

// the segment's records, as far as they are used here (they have no header yet): only constructors are called, and
// the functions of cIGZUnknown through the first base (which really is cIGZPersistDBSerialRecord; its other
// functions are left out, or the class would be abstract)
class cGZDBRecordPackedFile : public cIGZUnknown, public cIGZPersistDBRecord
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cGZPersistResourceKey GetKey() const;
	virtual int32_t GetAccessFlags() const;
	virtual bool Close();
	virtual bool GetFieldVoid(void *data, uint32_t size);
	virtual bool SetFieldVoid(const void *data, uint32_t size);
	virtual uint32_t GetSize();
	virtual bool SetSize(uint32_t size);
	virtual uint32_t GetPosition();
	virtual bool SeekAbsolute(uint32_t position);
	virtual bool SeekRelative(int32_t offset);
	static void *operator new(size_t) { return gRecPool.Allocate(); }
};

class cGZDBWriteRecordPackedFile : public cGZDBRecordPackedFile
{
public:
	cGZDBWriteRecordPackedFile(uint32_t position, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool flag);   // 0x00970C4D
	cGZDBWriteRecordPackedFile(uint8_t *data, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool flag);   // 0x00970E67
};

// enters a record in the table of open records, which holds a reference to it
__forceinline void AddOpenRecord(cGZDBSegmentPackedFile::OpenRecordMap &openRecords, const cGZPersistResourceKey &key, cGZDBRecordPackedFile *record)
{
	cGZDBSegmentPackedFile::OpenRecordMap::value_type entry(key, record);
	record->AddRef();
	openRecords.insert(entry);
}

#pragma code_seg(".text$00971178")
// Opens an existing record for writing: a compressed one is unpacked into memory, any other is
// written in place in the file. A key without a record gets a new one.
bool cGZDBSegmentPackedFile::DoOpenRecordForWrite(const cGZPersistResourceKey &key, cIGZPersistDBRecord **outPtr)
{
	bool result = false;
	if ((openFlags & 3) && (openFlags & 2))
	{
		OpenRecordMap::iterator openRecord = openRecords.find(key);
		if (openRecord == openRecords.end())
		{
			RecordIndex::iterator info = recordIndex->find(key);
			if (info != recordIndex->end())
			{
				cGZDBRecordPackedFile *record;
				if (compressedRecords.find(key) != compressedRecords.end())
				{
					uint8_t *data = NULL;
					uint32_t size = 0;
					if (DecompressRecord(info->second.position, info->second.size, data, size))
					{
						record = new cGZDBWriteRecordPackedFile(data, size, key, this, true);
						record->AddRef();
						*outPtr = record;
						delete data;
						result = true;
					}
				}
				else
				{
					record = new cGZDBWriteRecordPackedFile(info->second.position, info->second.size, key, this, true);
					record->AddRef();
					*outPtr = record;
					result = true;
				}
				if (result)
					AddOpenRecord(openRecords, key, record);
			}
			else
				result = DoCreateNewRecord(key, outPtr);
		}
	}
	return result;
}
#pragma code_seg()
