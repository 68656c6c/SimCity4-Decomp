// flags: o1
#include <deque>
#include "cGZDBSegmentPackedFile.h"
#include "cIGZPersistResourceKeyList.h"

// the list of keys a segment fills in (a deque at +0x18)
class cGZPersistResourceKeyList : public cIGZPersistResourceKeyList
{
public:
	cGZPersistResourceKeyList();   // 0x00974E7A
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Insert(const cIGZPersistResourceKeyList &list);
	virtual bool Insert(const cGZPersistResourceKey &key);
	virtual bool Erase(const cGZPersistResourceKey &key);
	virtual bool EraseAll();
	virtual void EnumKeys(EnumKeysFunctionPtr callback, void *context) const;
	virtual bool IsPresent(const cGZPersistResourceKey &key) const;
	virtual uint32_t Size() const;
	virtual const cGZPersistResourceKey &GetKey(uint32_t index) const;
	uint32_t unknown04[4];
	uint32_t refCount;           // +0x14
	std::deque<cGZPersistResourceKey> keys;   // +0x18
};

#pragma code_seg(".text$009700E5")
cGZDBSegmentPackedFile::~cGZDBSegmentPackedFile()
{
	Shutdown();
}

#pragma code_seg(".text$009710F2")
bool cGZDBSegmentPackedFile::Close()
{
	bool result;
	uint32_t flags = openFlags;
	if (flags & 3)
	{
		if (flags & 2)
		{
			result = CloseOpenRecords();
			if (result)
				result = Flush();
		}
		else
			result = true;
		delete recordIndex;
		recordIndex = 0;
		usedTypes.Clear();
		usedGroups.Clear();
		holes.clear();
		compressedRecords.clear();
		file.Close();
		openFlags = 0;
	}
	else
		result = true;
	return result;
}

#pragma code_seg(".text$009708BE")
bool cGZDBSegmentPackedFile::CopyDatabaseRecord(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord)
{
	cRZCriticalSectionHolder lock(criticalSection);
	bool succeeded = false;
	if (copyFromSegmentToSelf)
	{
		if (segment->TestForRecord(key))
		{
		cIGZDBSegmentPackedFile *packedFile = 0;
		bool retry = true;
		if (segment->QueryInterface(0x286D4A6A, (void **)&packedFile))
		{
			if (packedFile->GetRecordCompressed(key))
			{
				uint32_t rawSize = packedFile->GetRecordSizeRaw(key);
				uint32_t decompressedSize = segment->GetRecordSize(key);
				if (rawSize != (uint32_t)-1)
				{
					uint8_t *rawBuffer = new uint8_t[rawSize];
					if (packedFile->ReadRecordRaw(key, rawBuffer, rawSize) != (uint32_t)-1 && WriteRecordRaw(key, rawBuffer, rawSize))
					{
						SetRecordCompressed(key, true, decompressedSize);
						if (!skipDeletingSourceRecord)
							segment->DeleteRecord(key);
						succeeded = true;
						retry = false;
					}
					delete[] rawBuffer;
				}
			}
			packedFile->Release();
			packedFile = 0;
		}
		if (retry)
		{
			uint32_t size = segment->GetRecordSize(key);
			if (size != (uint32_t)-1)
			{
				uint8_t *buffer = new uint8_t[size];
				if (segment->ReadRecord(key, buffer, size) && WriteRecord(key, buffer, size))
				{
					if (!skipDeletingSourceRecord)
						segment->DeleteRecord(key);
					succeeded = true;
				}
				delete[] buffer;
			}
		}
		}
	}
	else
	{
		if (TestForRecord(key))
		{
		cIGZDBSegmentPackedFile *packedFile = 0;
		bool retry = true;
		if (segment->QueryInterface(0x286D4A6A, (void **)&packedFile))
		{
			if (GetRecordCompressed(key))
			{
				uint32_t rawSize = GetRecordSizeRaw(key);
				uint32_t decompressedSize = GetCompressedValue(key);
				if (rawSize != (uint32_t)-1)
				{
					uint8_t *rawBuffer = new uint8_t[rawSize];
					if (ReadRecordRaw(key, rawBuffer, rawSize) != (uint32_t)-1 && packedFile->WriteRecordRaw(key, rawBuffer, rawSize))
					{
						packedFile->SetRecordCompressed(key, true, decompressedSize);
						if (!skipDeletingSourceRecord)
							DeleteRecord(key);
						succeeded = true;
						retry = false;
					}
					delete[] rawBuffer;
				}
			}
			packedFile->Release();
			packedFile = 0;
		}
		if (retry)
		{
			uint32_t size = GetRecordSize(key);
			if (size != (uint32_t)-1)
			{
				uint8_t *buffer = new uint8_t[size];
				if (ReadRecord(key, buffer, size) && segment->WriteRecord(key, buffer, size))
				{
					if (!skipDeletingSourceRecord)
						DeleteRecord(key);
					succeeded = true;
				}
				delete[] buffer;
			}
		}
		}
	}
	return succeeded;
}

#pragma code_seg(".text$00970B4F")
uint32_t cGZDBSegmentPackedFile::CopyDatabaseRecords(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord)
{
	cRZCriticalSectionHolder lock(criticalSection);
	uint32_t recordsCopied = 0;
	Lock();
	segment->Lock();
	cGZPersistResourceKeyList *keyList = new cGZPersistResourceKeyList();
	keyList->AddRef();
	if (copyFromSegmentToSelf)
		segment->GetResourceKeyList(keyList, filter);
	else
		GetResourceKeyList(keyList, filter);
	std::deque<cGZPersistResourceKey>::iterator it = keyList->keys.begin();
	std::deque<cGZPersistResourceKey>::iterator end = keyList->keys.end();
	for (; it != end; ++it)
	{
		if (CopyDatabaseRecord(segment, *it, copyFromSegmentToSelf, skipDeletingSourceRecord))
			++recordsCopied;
	}
	keyList->Release();
	segment->Unlock();
	Unlock();
	return recordsCopied;
}

#pragma code_seg(".text$00972542")
uint32_t cGZDBSegmentPackedFile::CopyDatabaseRecords(cIGZString const &otherPath, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord)
{
	cRZCriticalSectionHolder lock(criticalSection);
	uint32_t recordsCopied = (uint32_t)-1;
	cGZDBSegmentPackedFile *otherFile = new cGZDBSegmentPackedFile;
	otherFile->AddRef();
	if (otherFile->Init())
	{
		if (otherFile->SetPath(otherPath))
		{
			bool writable;
			if (!copyFromSegmentToSelf || !skipDeletingSourceRecord)
				writable = true;
			else
				writable = false;
			if (otherFile->Open(true, writable))
			{
				recordsCopied = CopyDatabaseRecords(otherFile, filter, copyFromSegmentToSelf, skipDeletingSourceRecord);
				otherFile->Close();
			}
		}
		otherFile->Shutdown();
	}
	otherFile->Release();
	return recordsCopied;
}

#pragma code_seg()
