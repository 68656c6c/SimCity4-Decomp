// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <deque>
#include <set>
#include <utility>
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResourceKeyList.h"
#include "tDBPFHeader.h"
#include "tHashIterator.h"
#include "tCompressedValueTable.h"
#include "tHoleSetD.h"
#include "tOpenRecordMapD.h"
#include "tU32Set.h"

typedef void *HANDLE;

class cIGZPersistResourceKeyFilter;

class cGZPersistDBSegment_009725FB : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_009725FB();
	virtual ~cGZPersistDBSegment_009725FB();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual bool GetResourceKeyList(cIGZPersistResourceKeyList &list);

	virtual bool TestForRecord(const cGZPersistResourceKey &key);
	virtual uint32_t GetRecordSize(const cGZPersistResourceKey &key);
	virtual bool OpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, int32_t accessMode);
	virtual bool CreateNewRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record);
	virtual bool CloseRecord(cIGZPersistDBRecord *record);
	virtual bool CloseRecord(cIGZPersistDBRecord **record);
	virtual bool AbortRecord(cIGZPersistDBRecord *record);
	virtual bool AbortRecord(cIGZPersistDBRecord **record);
	virtual bool DeleteRecord(const cGZPersistResourceKey &key);
	virtual uint32_t ReadRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);
	virtual bool WriteRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);

	virtual void FinalRelease_009725FB();

	virtual bool DoTestForRecord_009725FB(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_009725FB(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_009725FB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_009725FB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_009725FB(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_009725FB(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_009725FB(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_009725FB(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_009725FB(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// (the containers are stood in for where only out-of-line members of their
// STLport instantiations are called)
struct KeyTGI_009725FB
{
	KeyTGI_009725FB() {}
	KeyTGI_009725FB(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

extern const char gDBPFSearchString_009725FB[16];   // 0x00AD7BE0

struct tRecordDataInfo_009725FB
{
	uint32_t unknown[4];
	uint32_t position;   // +0x10
	uint32_t size;       // +0x14
};

// the record's entry in the table of open records (cGZDBSerialRecord based)
class tOpenRec_009725FB : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
public:
	uint8_t unknown08[0x38];
	uint32_t mode;       // +0x40
	uint32_t unknown44;  // +0x44
	uint32_t unknown48;
	uint32_t unknown4C;  // +0x4C
};

struct tRecordPair_009725FB
{
	tRecordPair_009725FB() {}
	KeyTGI_009725FB key;
	uint32_t position;
	uint32_t size;
};

inline bool operator!=(const tHashIterator &a, const tHashIterator &b)
{
	return a.node != b.node;
}

class tRecordIndex_009725FB
{
public:
	tRecordIndex_009725FB();                                         // 0x00969AD5
	~tRecordIndex_009725FB();                                        // 0x0099784E
	tRecordDataInfo_009725FB *FindNode_009725FB(const KeyTGI_009725FB &key);           // 0x0096EEA9
	tHashIterator find(const KeyTGI_009725FB &key) { return tHashIterator(FindNode_009725FB(key), this); }
	tHashIterator end() { return tHashIterator(NULL, this); }
	tPairResult Insert(const tRecordPair_009725FB &value);           // 0x0097005C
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

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_009725FB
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

	// the cGZPersistDBSegment_009725FB base's methods that are overridden
	virtual bool Init(uint32_t segmentID, const cIGZString &path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID() const;
	virtual bool SetSegmentID(const uint32_t &id);
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_009725FB();
	virtual bool DoTestForRecord_009725FB(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_009725FB(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_009725FB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_009725FB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_009725FB(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_009725FB(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_009725FB(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_009725FB(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_009725FB(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_009725FB(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecord_009725FB(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_009725FB(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_009725FB(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_009725FB(int32_t position);
	virtual bool ReadFileSpan_009725FB(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_009725FB(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_009725FB(const void *data, uint32_t offset, uint32_t length);

public:
	bool WriteHeaderRecord_009725FB();                 // 0x0096E37B
	bool FlushStep1_009725FB();                        // 0x0096FE20 (inferred)
	bool FlushStep2_009725FB();                        // 0x0096EF02
	bool FlushStep3_009725FB();                        // 0x0096FB0F
	bool FlushStep4_009725FB();                        // 0x0096EF83
	bool CloseOpenRecords_009725FB();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_009725FB(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_009725FB(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_009725FB(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_009725FB(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_009725FB(tOpenRec_009725FB *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_009725FB(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_009725FB();
	bool ReadHoleRecord_009725FB();                    // 0x0096FC95 (inferred)
	uint32_t FindHeaderRecord();              // 0x009725FB
	bool ReadIndexRecord_009725FB();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_009725FB();                  // 0x00972999 (inferred)
	bool VerifyHoleRecordIntegrity_009725FB();
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_009725FB *recordIndex;            // +0x24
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

#pragma code_seg(".text$009725FB")
uint32_t cGZDBSegmentPackedFile::FindHeaderRecord()
{
	uint32_t headerPosition = (uint32_t)-1;
	bool wasFileOpen = file.IsOpen();
	if (!wasFileOpen)
	{
		file.SetPath(path);
		file.Open(1, 2, 1);
	}
	if (file.IsOpen())
	{
		if ((uint32_t)file.Length() > 0x10)
		{
			std::string haystack_009725FB(0x200, 0);
			std::string needle(gDBPFSearchString_009725FB, 0x10);
			needle[0] = ~needle[0];
			uint32_t byteCount = 0x200;
			file.SeekToBegin();
			while (byteCount == 0x200)
			{
				uint32_t position = file.Position();
				byteCount = 0x200;
				if (!file.ReadWithCount(&haystack_009725FB[0], byteCount))
					break;
				haystack_009725FB.resize(byteCount, 0);
				uint32_t offset = haystack_009725FB.find(needle);
				if (offset != std::string::npos)
				{
					headerPosition = position + offset + 0x10;
					uint32_t resumePosition = file.Position();
					file.SeekToPosition(headerPosition);
					char signature[4];
					if (file.Read(signature, 4) && signature[0] == 'D' && signature[1] == 'B' && signature[2] == 'P' && signature[3] == 'F')
						break;
					file.SeekToPosition(resumePosition);
				}
				file.SeekToRelativePosition(-0x10);
			}
		}
		if (!wasFileOpen)
			file.Close();
	}
	return headerPosition;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: noratheexplora; model Claude Opus 5.6
