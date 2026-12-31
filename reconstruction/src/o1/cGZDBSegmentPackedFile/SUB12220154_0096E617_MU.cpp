// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion;
// the class is declared here only as far as these methods need, with the
// original's layout.
#include <vector>
#include <deque>
#include <hash_map>
#include <set>
#include <map>
#include <utility>
#include "cRZString.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResourceKeyList.h"
#include "tDBPFHeader.h"
#include "cGZPersistResourceKey.h"
#include "cRZFile.h"
#include "cRZCriticalSection.h"
#include "tHoleSetD.h"
#include "tU32Set.h"

typedef void *HANDLE;

// The buffers' resize(n) is an out-of-line STLport instantiation in the
// original (0x00478AA0); this STLport would expand it inline, so it is

class cIGZPersistResourceKeyFilter;

class cGZPersistDBSegment_0096E617 : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment_0096E617();
	virtual ~cGZPersistDBSegment_0096E617();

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

	virtual void FinalRelease_0096E617();

	virtual bool DoTestForRecord_0096E617(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0096E617(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0096E617(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0096E617(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0096E617(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0096E617(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_0096E617(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0096E617(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0096E617(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// the key as the record index stores it
struct KeyTGI_0096E617
{
	KeyTGI_0096E617() {}
	bool operator==(const KeyTGI_0096E617 &other) const;   // 0x0096D895
	KeyTGI_0096E617(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tRecordSpan_0096E617
{
	uint32_t position;
	uint32_t size;
};

// pool the record objects come from (the global at 0x00B17A14)
class tRecPool_0096E617
{
public:
	void *Allocate();   // 0x005A6290
};
extern tRecPool_0096E617 gRecPool_0096E617;   // 0x00B17A14

// non-abstract stand-ins for the record classes (only their constructors are
// called; the objects are used through the first base's vtable)
class tRecShellA_0096E617
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class tRecShell_0096E617 : public tRecShellA_0096E617, public cIGZPersistDBRecord
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cGZPersistResourceKey GetKey() const;
	virtual int32_t GetAccessFlags() const;
	virtual bool Close();
	static void *operator new(size_t) { return gRecPool_0096E617.Allocate(); }
};

class cGZDBSegmentPackedFile;

// (buckets by instance)
struct ResourceKeyHash_0096E617
{
	size_t operator()(cGZPersistResourceKey const key) const { return key.instance; }
};
struct KeyTGIHash_0096E617
{
	size_t operator()(KeyTGI_0096E617 const key) const { return key.instance; }
};
typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash_0096E617> tCompressedValueTable_0096E617;
typedef std::hash_map<KeyTGI_0096E617, tRecordSpan_0096E617, KeyTGIHash_0096E617> tRecordIndex_0096E617;
typedef std::multimap<cGZPersistResourceKey, tRecShell_0096E617 *> tOpenRecordMap_0096E617;

class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment_0096E617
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

	// the cGZPersistDBSegment_0096E617 base's methods that are overridden
	virtual bool Init(uint32_t segmentID, const cIGZString &path, bool allowOpen);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID() const;
	virtual bool SetSegmentID(const uint32_t &id);
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter *filter);
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);
	virtual void FinalRelease_0096E617();
	virtual bool DoTestForRecord_0096E617(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0096E617(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0096E617(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0096E617(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0096E617(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0096E617(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_0096E617(cGZPersistResourceKey const &key);
	virtual uint32_t DoReadRecord_0096E617(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0096E617(cGZPersistResourceKey const &key, void *data, uint32_t length);

	// the packed file's own additions
	virtual bool DoOpenRecordForWrite_0096E617(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoReadRecord_0096E617(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool DoWriteRecord_0096E617(cGZPersistResourceKey const &key, cIGZString const &filename);
	virtual bool GetModificationTime_0096E617(uint32_t &creationTime, uint32_t &modificationTime);
	virtual bool SeekAbsolute_0096E617(int32_t position);
	virtual bool ReadFileSpan_0096E617(void *data, uint32_t offset, uint32_t length);
	virtual bool ReadFileSpanWithCount_0096E617(void *data, uint32_t offset, uint32_t &length);
	virtual bool WriteFileSpan_0096E617(const void *data, uint32_t offset, uint32_t length);

public:
	bool DecompressData(const uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize);   // 0x0096E617
	bool WriteHeaderRecord_0096E617();                 // 0x0096E37B
	bool FlushStep1_0096E617();                        // 0x0096FE20 (inferred)
	bool FlushStep2_0096E617();                        // 0x0096EF02
	bool FlushStep3_0096E617();                        // 0x0096FB0F
	bool FlushStep4_0096E617();                        // 0x0096EF83
	bool CloseOpenRecords_0096E617();                  // 0x0096FA6B
	uint32_t CopyDatabaseRecordsFrom_0096E617(cIGZPersistDBSegment *segment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);
	bool CopyDatabaseRecord_0096E617(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts_0096E617(uint32_t type, uint32_t group, bool add);   // 0x0097139C
	uint32_t GetCompressedValue_0096E617(const cGZPersistResourceKey &key);    // 0x00970030
	void WriteOpenRecord_0096E617(tRecShell_0096E617 *rec, const cGZPersistResourceKey &key);   // 0x00971617
	void ReleaseOpenRecord_0096E617(cIGZPersistDBRecord *rec);                        // 0x0096E363
	bool VerifyHeaderRecordIntegrity_0096E617();
	bool DecompressRecord_0096E617(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);   // 0x0096E6F4
	bool VerifyIndexRecordIntegrity_0096E617();        // 0x0096FC95
	bool ReadHoleRecord_0096E617();                    // 0x0096FCE8
	bool ReadCompressedSetRecord_0096E617();           // 0x009718B9
	bool WriteEmptyHeaderRecord_0096E617();            // 0x0096E99A
	uint32_t FindHeaderRecord_0096E617();              // 0x009725FB
	bool ReadIndexRecord_0096E617();                   // 0x00972761 (inferred)
	bool ReadHeaderRecord_0096E617();                  // 0x00972999
	bool VerifyHoleRecordIntegrity_0096E617();
protected:
	bool isInitialized;                   // +0x14
	uint32_t segmentID;                   // +0x18
	uint32_t openFlags;                   // +0x1C (1 readable, 2 writable)
	uint32_t unknown20;                   // +0x20
	tRecordIndex_0096E617 *recordIndex;            // +0x24
	bool recordsChanged;                  // +0x28
	cRZString path;                       // +0x2C
	cRZFile file;                         // +0x40
	uint32_t fileStartingOffset;          // +0xC0
	uint32_t readBufferSize;              // +0xC4
	uint32_t writeBufferSize;             // +0xC8
	uint32_t nextUserVersionMajor;        // +0xCC
	uint32_t nextUserVersionMinor;        // +0xD0
	uint32_t unknownD4;                   // +0xD4
	tOpenRecordMap_0096E617 openRecords;          // +0xD8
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
	bool compressedRecordsChanged;        // +0x184
	bool compressAllRecords;              // +0x185
	uint8_t unknown186[2];                // +0x186
	tU32Set compressedTypes;              // +0x188
	tU32Set compressedGroups;             // +0x19C
	tCompressedValueTable_0096E617 compressedRecords;   // +0x1B0
	void *buffer1C4;                      // +0x1C4
};

class cRZFastCompression3_0096E617
{
public:
	cRZFastCompression3_0096E617();   // 0x00A6E193
	virtual ~cRZFastCompression3_0096E617();   // 0x00A6D936
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool CompressData_0096E617(const void *src, uint32_t srcLength, uint8_t *dest, uint32_t &destLength);
	virtual bool DecompressData(const uint8_t *src, uint32_t srcLength, void *dest, uint32_t &destLength);
	virtual uint32_t GetMaxLengthRequiredForCompressedData_0096E617(uint32_t srcLength);
	virtual uint32_t GetLengthOfCompressedData_0096E617(const uint8_t *src);
	virtual uint32_t GetLengthOfDecompressedData(const uint8_t *src);   // 0x00A6E105
	virtual void GetCompressionVersionString_0096E617(cIGZString &version);
	void EnableQuickCompression_0096E617(bool enable);   // 0x00A6D98F
	bool ValidateCompressedData(const uint8_t *data, uint32_t length);   // 0x00A6E14A
protected:
	uint32_t refCount;
	bool quickCompression;
};

#pragma code_seg(".text$0096E617")
bool cGZDBSegmentPackedFile::DecompressData(const uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize)
{
	bool result = false;
	cRZFastCompression3_0096E617 compressor;
	bool valid = compressor.ValidateCompressedData(data, size);
	if (valid)
	{
		bool noTarget = decompressedData == NULL;
		uint32_t realSize = compressor.GetLengthOfDecompressedData(data);
		if (noTarget)
		{
			try
			{
				decompressedSize = realSize;
				decompressedData = new uint8_t[realSize];
			}
			catch (...)
			{
				decompressedData = NULL;
			}
		}
		if (decompressedData != NULL && decompressedSize >= realSize)
		{
			if (size == 0 || decompressedSize == 0)
				result = true;
			else if (compressor.DecompressData(data, size, decompressedData, decompressedSize))
				result = true;
			else
			{
				decompressedSize = 0;
				if (noTarget)
				{
					delete[] decompressedData;
					decompressedData = NULL;
				}
			}
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
