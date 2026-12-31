// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <deque>
#include <set>
#include <utility>
#include <algorithm>
#include <string.h>
#include "cRZString.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSerialRecord.h"
#include "tDBPFHeader.h"
#include "tHashIterator.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceKeyList.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "tCompressedValueTable.h"
#include "tHoleSetD.h"
#include "tMapIterator.h"
#include "tOpenRecordMapD.h"
#include "tU32Set.h"

typedef void *HANDLE;

// The buffers' resize(n) is an out-of-line STLport instantiation in the
// original (0x00478AA0); this STLport would expand it inline, so it is

class cIGZPersistResourceKeyFilter_0096EF83;

class cIGZPersistDBSegment_0096EF83 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool Open(bool readable, bool writable) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual bool Flush() = 0;
	virtual void GetPath(cIGZString &out) const = 0;
	virtual bool SetPath(cIGZString const &path) = 0;
	virtual bool Lock() = 0;
	virtual bool Unlock() = 0;
	virtual uint32_t GetSegmentID_0096EF83() const = 0;
	virtual bool SetSegmentID_0096EF83(uint32_t const &id) = 0;
	virtual uint32_t GetRecordCount_0096EF83(cIGZPersistResourceKeyFilter_0096EF83 *filter) = 0;
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_0096EF83 *filter) = 0;
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList &list) = 0;
	virtual bool TestForRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out) = 0;
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord **record) = 0;
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord **record) = 0;
	virtual bool DeleteRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment_0096EF83 : public cIGZPersistDBSegment_0096EF83
{
public:
	cGZPersistDBSegment_0096EF83();
	virtual ~cGZPersistDBSegment_0096EF83();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_0096EF83 *filter);
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize_0096EF83(cGZPersistResourceKey const &key);
	virtual bool OpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags);
	virtual bool CreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out);
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool CloseRecord_0096EF83(cIGZPersistDBRecord **recordPtr);
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool AbortRecord_0096EF83(cIGZPersistDBRecord **recordPtr);
	virtual bool DeleteRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease_0096EF83();

	virtual bool DoTestForRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0096EF83(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_0096EF83(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI_0096EF83
{
	KeyTGI_0096EF83() {}
	KeyTGI_0096EF83(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};


struct tRecordDataInfo_0096EF83
{
	uint32_t unknown[4];
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
};

// the record's entry in the table of open records (cGZDBSerialRecord based)
class tOpenRec_0096EF83 : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
public:
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40
	uint32_t unknown44;  // +0x44
	uint32_t unknown48;
	uint32_t unknown4C;  // +0x4C
};


struct tRecordPair_0096EF83
{
	tRecordPair_0096EF83() {}
	tRecordPair_0096EF83(const tRecordPair_0096EF83 &o) : key(o.key), position(o.position), size(o.size) {}
	tRecordPair_0096EF83(const KeyTGI_0096EF83 &k, uint32_t s, uint32_t p) : key(k), position(p), size(s) {}
	KeyTGI_0096EF83 key;
	uint32_t position;
	uint32_t size;
};

inline bool operator!=(const tHashIterator &a, const tHashIterator &b)
{
	return a.node != b.node;
}

class tRecordIndex_0096EF83
{
public:
	tRecordIndex_0096EF83();                                         // 0x00969AD5
	~tRecordIndex_0096EF83();                                        // 0x0099784E
	tRecordDataInfo_0096EF83 *FindNode_0096EF83(const KeyTGI_0096EF83 &key);           // 0x0096EEA9
	tHashIterator begin();                                  // 0x0097C081
	tHashIterator find(const KeyTGI_0096EF83 &key) { return tHashIterator(FindNode_0096EF83(key), this); }
	tHashIterator end() { return tHashIterator(NULL, this); }
	tPairResult Insert(const tRecordPair_0096EF83 &value);           // 0x0097005C
	void Erase(tHashIterator it);                           // 0x0097C221
	uint32_t storage[5];
};

inline bool operator!=(const tMapIterator &a, const tMapIterator &b)
{
	return a.node != b.node;
}

inline bool operator==(const tMapIterator &a, const tMapIterator &b)
{
	return a.node == b.node;
}



class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_0096EF83
{
public:
	cGZDBSegmentPackedFile();   // 0x0097212D
	cGZDBSegmentPackedFile *Construct();   // (the constructor, called under another name)
	virtual ~cGZDBSegmentPackedFile();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment();
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetFileStartingOffset() const;
	virtual bool SetFileStartingOffset(uint32_t offset);
	virtual void GetPath(cIGZString &path) const;
	virtual bool SetPath(cIGZString const &path);
	virtual void GetCurrentUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);
	virtual void GetNextUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);
	virtual void SetNextUserVersion(uint32_t majorVersion, uint32_t minorVersion);
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual bool SetHoleUseFlags(int32_t flags);
	virtual void SetHoleCompactionMinimumRatio(float minRatio);
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key);
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord *record, cIGZFile **outFile);
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key);
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);
	virtual bool WriteRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key);
	virtual uint32_t GetUsedTypeCount();
	virtual uint32_t GetUsedGroupCount();
	virtual void EnableUsedTypeAndGroupCounting(bool enabled);
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment *targetSegment, cIGZPersistResourceKeyFilter *filter, bool unknown3, bool keepOriginalRecords);
	virtual uint32_t CopyDatabaseRecords(const cIGZString &targetPath, cIGZPersistResourceKeyFilter *filter, bool unknown3, bool keepOriginalRecords);
	virtual bool CompactDatabase();
	virtual bool VerifyDatabase();
	virtual bool EnableCompressionForAllRecords(bool value);
	virtual bool EnableCompressionByType(uint32_t type, bool value);
	virtual bool EnableCompressionByGroup(uint32_t group, bool value);
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key);
	virtual void SetRecordCompressed(const cGZPersistResourceKey &key, bool compress, uint32_t uncompresedSize);
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key);
	virtual bool AllocateSpace(uint32_t &unknown1, uint32_t unknown2);
	virtual bool FreeSpace(uint32_t unknown1, uint32_t unknown2);
	virtual bool ReallocateSpace(const cGZPersistResourceKey &key, uint32_t &unknown2, uint32_t unknown3);
	virtual bool GetFreeSpaceMetrics(uint32_t &unknown1, uint32_t &unknown2);

	// the cGZPersistDBSegment_0096EF83 base's methods that are overridden
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0096EF83() const;
	virtual bool SetSegmentID_0096EF83(uint32_t const &id);
	virtual uint32_t GetRecordCount_0096EF83(cIGZPersistResourceKeyFilter_0096EF83 *filter);
	virtual uint32_t GetResourceKeyList_0096EF83(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter_0096EF83 *filter);
	virtual void FinalRelease_0096EF83();
	virtual bool DoTestForRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0096EF83(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0096EF83(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_0096EF83(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0096EF83(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_0096EF83(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecordFile_0096EF83(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecordFile_0096EF83(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_0096EF83(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0096EF83(int32_t position);
	virtual bool ReadFileSpan_0096EF83(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0096EF83(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0096EF83(const void *data, uint32_t offset, uint32_t length);

public:
	bool WriteHeaderRecord_0096EF83();                 // 0x0096E37B
	bool WriteIndexRecord_0096EF83();                  // 0x0096FB0F
	bool WriteHoleRecord();                   // 0x0096EF83
	bool WriteCompressedSetRecord_0096EF83();          // 0x0096FE20
	bool ShouldCompactDatabase_0096EF83();             // 0x0096EF02
	bool CloseOpenRecords_0096EF83();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_0096EF83(cIGZPersistDBSegment_0096EF83 *segment, cIGZPersistResourceKeyFilter_0096EF83 *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_0096EF83(cIGZPersistDBSegment_0096EF83 *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_0096EF83(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_0096EF83(const cGZPersistResourceKey &key);    // 0x00970030
	bool WriteOpenRecord_0096EF83(tOpenRec_0096EF83 *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_0096EF83(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_0096EF83();
	bool DecompressRecord_0096EF83(const cGZPersistResourceKey &key, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096FF7E
	bool DecompressRecord_0096EF83(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_0096EF83();        // 0x0096FC95
	bool ReadHoleRecord_0096EF83();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_0096EF83();           // 0x009718B9
	void WriteEmptyHeaderRecord_0096EF83();            // 0x0096E99A
	uint32_t FindHeaderRecord_0096EF83();              // 0x009725FB
	bool ReadIndexRecord_0096EF83();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_0096EF83();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_0096EF83();
	bool ShouldRecordBeCompressed_0096EF83(const cGZPersistResourceKey &key, uint32_t size);   // 0x0096FF01
	static bool __stdcall CompressData_0096EF83(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096E4DC
	bool DecompressData_0096EF83(uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize);   // 0x0096E617
	bool ShouldRecordBeCompressed_0096EF83(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0096EF83 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMapD openRecords;           // +0xD8
	tDBPFHeader header;                   // +0xE4
	int32_t holeUseFlags;                 // +0x144
	float holeCompactionMinimumRatio;     // +0x148
	tHoleSetD holes;                      // +0x14C
	bool holesChanged;                    // +0x158
	uint8_t unknown159;                   // +0x159
	bool countingEnabled;                 // +0x15A
	uint8_t unknown15B;                   // +0x15B
	tU32Set usedTypes;                    // +0x15C
	tU32Set usedGroups;                   // +0x170
	uint8_t unknown184;                   // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set compressedTypes;              // +0x188
	tU32Set compressedGroups;             // +0x19C
	tCompressedValueTable compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

struct tHoleNode_0096EF83
{
	uint32_t unknown00;
	uint32_t unknown04;
	tHoleNode_0096EF83 *left;      // +0x08
	uint32_t unknown0C;
	uint32_t position;    // +0x10
	uint32_t size;        // +0x14
};
void *NextNodeD_0096EF83(void *node);   // 0x0040D4C0 (cdecl)

struct tHoleRec_0096EF83
{
	uint32_t position, size;
	tHoleRec_0096EF83() {}   // 0x0096D8B9 (empty)
};

#pragma code_seg(".text$0096EF83")
bool cGZDBSegmentPackedFile::WriteHoleRecord()
{
	bool result = true;
	if ((openFlags & 3) && (openFlags & 2) && holesChanged)
	{
		if (holes.storage[1] != header.holeEntryCount)
		{
			result = FreeSpace(header.holeRecordOffset, header.holeRecordSize);
			if (result && holes.storage[1] != 0)
			{
				header.holeRecordSize = holes.storage[1] * 8;
				result = AllocateSpace(header.holeRecordOffset, header.holeRecordSize);
			}
		}
		if (result)
		{
			uint32_t count = holes.storage[1];
			if (count == 0)
			{
				header.holeRecordOffset = 0;
				header.holeEntryCount = 0;
				header.holeRecordSize = 0;
			}
			else
			{
				header.holeRecordSize = holes.storage[1] * 8;
				header.holeEntryCount = holes.storage[1];
				tHoleRec_0096EF83 *table = new tHoleRec_0096EF83[holes.storage[1]];
				tHoleNode_0096EF83 *head = *(tHoleNode_0096EF83 **)&holes;
				tHoleNode_0096EF83 *node = head->left;
				if (node != head)
				{
					tHoleRec_0096EF83 *cursor = table;
					do
					{
						cursor->position = node->position;
						cursor->size = node->size;
						node = (tHoleNode_0096EF83 *)NextNodeD_0096EF83(node);
						cursor++;
					} while (node != head);
				}
				result = WriteFileSpan_0096EF83(table, header.holeRecordOffset, header.holeRecordSize);
				delete table;
			}
		}
		else
		{
			header.holeRecordOffset = 0;
			header.holeEntryCount = 0;
			header.holeRecordSize = 0;
		}
		holesChanged = false;
	}
	return result;
}




#pragma code_seg()
// submitted: e7-a; model claude-fable-5-2
