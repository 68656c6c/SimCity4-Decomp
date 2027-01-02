// flags: o1
#include "cGZDBSegmentPackedFile.h"

// The body stands here because cl orders the stores of the new entry in DoOpenRecord differently without it.
inline bool cGZPersistResourceKey::operator<(const cGZPersistResourceKey &other) const    // 0x00662810
{
	if (type != other.type)
		return type < other.type;
	if (group != other.group)
		return group < other.group;
	return instance < other.instance;
}

// pool the record objects come from
class tRecPool
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool gReadMemoryRecordPool;   // 0x00B17A04
extern tRecPool gReadFileRecordPool;     // 0x00B179F4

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

	uint8_t unknown_0x08[0x38];
	uint32_t mode;       // +0x40 (1 in the file, 2 in memory)
	uint32_t position;   // +0x44 (file position, or the shared buffer)
	uint32_t unknown_0x48;
	uint32_t size;       // +0x4C
};

struct tGZDBSharedData;

class cGZDBReadRecordRAM : public cGZDBRecordPackedFile
{
public:
	cGZDBReadRecordRAM(tGZDBSharedData *shared, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool useLittleEndian);   // 0x0096D9D1
	cGZDBReadRecordRAM(uint8_t *data, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool useLittleEndian);   // 0x0096DA30
	static void *operator new(size_t) { return gReadMemoryRecordPool.Allocate(); }
};

class cGZDBReadRecordPackedFile : public cGZDBRecordPackedFile
{
public:
	cGZDBReadRecordPackedFile(uint32_t position, uint32_t size, const cGZPersistResourceKey &key, cGZDBSegmentPackedFile *segment, bool useLittleEndian);   // 0x0096D8D0
	static void *operator new(size_t) { return gReadFileRecordPool.Allocate(); }
};

// The full record object behind the record interface. The test is redundant: DoOpenRecord has just tested the pointer, and static_cast
// keeps a null pointer by itself. The original shows no test; without it cl orders the stores of the new entry differently. A guess.
inline cGZDBRecordPackedFile *AsRecordPackedFile(cIGZPersistDBRecord *record)
{
	if (!record)
		return NULL;
	return static_cast<cGZDBRecordPackedFile *>(record);
}

// Opens a record for reading: from an open record, unpacked or read into memory, or in place in the file.
#pragma code_seg(".text$009701FD")
bool cGZDBSegmentPackedFile::DoOpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **outPtr, int32_t accessMode)
{
	cIGZPersistDBRecord *record = NULL;
	if (openFlags & 3)
	{
		if (accessMode & 2)
			return DoOpenRecordForWrite(key, outPtr);
		if (accessMode & 1)
		{
			OpenRecordMap::iterator openRecord = openRecords.find(key);
			if (openRecord != openRecords.end())
			{
				cGZDBRecordPackedFile *open = openRecord->second;
				if (!(open->GetAccessFlags() & 2))
				{
					if (open->mode == 2)
					{
						record = new cGZDBReadRecordRAM(reinterpret_cast<tGZDBSharedData *>(open->position), open->size, key, this, true);
						record->AddRef();
					}
					else if (open->mode == 1)
					{
						record = new cGZDBReadRecordPackedFile(open->position, open->size, key, this, true);
						record->AddRef();
					}
				}
			}
			else
			{
				RecordIndex::iterator info = recordIndex->find(key);
				if (info != recordIndex->end())
				{
					const RecordDataInfo &span = info->second;
					if (compressedRecords.find(key) != compressedRecords.end())
					{
						uint8_t *data = NULL;
						uint32_t size = 0;
						if (DecompressRecord(span.position, span.size, data, size))
						{
							record = new cGZDBReadRecordRAM(data, size, key, this, true);
							record->AddRef();
						}
					}
					else if (span.size <= unknown_0xD4)
					{
						uint8_t *data = new uint8_t[span.size];
						if (ReadFileSpan(data, span.position, span.size))
						{
							record = new cGZDBReadRecordRAM(data, span.size, key, this, true);
							record->AddRef();
						}
						else
							delete[] data;
					}
					else
					{
						record = new cGZDBReadRecordPackedFile(span.position, span.size, key, this, true);
						record->AddRef();
					}
				}
			}
			if (record)
			{
				OpenRecordMap::value_type entry(key, AsRecordPackedFile(record));
				entry.second->AddRef();
				openRecords.insert(entry);
			}
		}
	}
	*outPtr = record;
	return record != NULL;
}
#pragma code_seg()
