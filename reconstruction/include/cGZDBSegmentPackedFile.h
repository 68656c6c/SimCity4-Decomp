#ifndef SC4_CGZDBSEGMENTPACKEDFILE_H
#define SC4_CGZDBSEGMENTPACKEDFILE_H
// cGZDBSegmentPackedFile: a database segment that is one packed file (DBPF), and its base class cGZPersistDBSegment.
// Bases, order of the slots and most names: work/gx/classtables (Mac build) and the two interface headers. The Mac names of the types inside the
// class are in the symbols of its hash tables (work/gx/winmac.tsv: 0x0096D895, 0x0096F290). The plain methods have
// their names from names/mac64_pairs.tsv and work/gx/winmac.tsv where these know the address; the other names describe the code.
// Members and their start values: the constructor 0x0097212D. Size: every operator new before a call of it asks for 0x1C8 bytes.
// cl puts all overloads of a name where the first one stands, the last one declared first.
#include <stddef.h>
#include <hash_map>
#include <map>
#include <set>
#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cIGZDBSegmentPackedFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cRZString.h"
#include "tDBPFHeader.h"
#include "tU32Set.h"

class cGZDBRecordPackedFile;

// Vtable 0x00AD8CA0. The public functions of slots 19 to 29 lock the segment and call the Do... function of the same name (slots 23 and 25
// through slots 24 and 26).
class cGZPersistDBSegment : public cIGZPersistDBSegment
{
public:
	cGZPersistDBSegment();   // 0x00976179

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // slot 0, 0x009756AA
	virtual uint32_t AddRef();   // slot 1, 0x009756CF
	virtual uint32_t Release();   // slot 2, 0x009756F6
	virtual bool Lock();   // slot 12, 0x00975977
	virtual bool Unlock();   // slot 13, 0x00975982
	virtual bool GetResourceKeyList(cIGZPersistResourceKeyList &list);   // slot 17, 0x00975963
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);   // slot 18, 0x0090CE94
	virtual bool TestForRecord(const cGZPersistResourceKey &key);   // slot 19, 0x0097573A
	virtual uint32_t GetRecordSize(const cGZPersistResourceKey &key);   // slot 20, 0x0097576E
	virtual bool OpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, int32_t accessMode);   // slot 21, 0x009757A0
	virtual bool CreateNewRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record);   // slot 22, 0x009757DA
	virtual bool CloseRecord(cIGZPersistDBRecord **record);   // slot 23, 0x00975845
	virtual bool CloseRecord(cIGZPersistDBRecord *record);   // slot 24, 0x00975811
	virtual bool AbortRecord(cIGZPersistDBRecord **record);   // slot 25, 0x0097589B
	virtual bool AbortRecord(cIGZPersistDBRecord *record);   // slot 26, 0x00975867
	virtual bool DeleteRecord(const cGZPersistResourceKey &key);   // slot 27, 0x009758BD
	virtual uint32_t ReadRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);   // slot 28, 0x009758F1
	virtual bool WriteRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);   // slot 29, 0x00975929

	virtual ~cGZPersistDBSegment();   // slot 30, 0x00975C3F
	virtual void FinalRelease();   // slot 31, 0x0097572E
	virtual bool DoTestForRecord(const cGZPersistResourceKey &key) = 0;   // slot 32
	virtual uint32_t DoGetRecordSize(const cGZPersistResourceKey &key) = 0;   // slot 33
	virtual bool DoOpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, int32_t accessMode) = 0;   // slot 34
	virtual bool DoCreateNewRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record) = 0;   // slot 35
	virtual bool DoCloseRecord(cIGZPersistDBRecord *record) = 0;   // slot 36
	virtual bool DoAbortRecord(cIGZPersistDBRecord *record) = 0;   // slot 37
	virtual bool DoDeleteRecord(const cGZPersistResourceKey &key) = 0;   // slot 38
	virtual uint32_t DoReadRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize) = 0;   // slot 39
	virtual bool DoWriteRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize) = 0;   // slot 40

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};

// Vtables 0x00AD87D0 (+0x00) and 0x00AD8728 (+0x04, cGZPersistDBSegment)
class cGZDBSegmentPackedFile : public cIGZDBSegmentPackedFile, public cGZPersistDBSegment
{
public:
	// a resource key as the record index stores it
	struct KeyTGI
	{
		KeyTGI() {}
		KeyTGI(const cGZPersistResourceKey &key) : type(key.type), group(key.group), instance(key.instance) {}
		bool operator==(const KeyTGI &other) const { return type == other.type && group == other.group && instance == other.instance; }

		uint32_t type;
		uint32_t group;
		uint32_t instance;
	};
	// where a record is in the file
	struct RecordDataInfo
	{
		RecordDataInfo() {}
		RecordDataInfo(uint32_t position, uint32_t size) : position(position), size(size) {}

		uint32_t position;
		uint32_t size;
	};
	struct KeyTGIHash
	{
		size_t operator()(const KeyTGI key) const { return key.instance; }
	};
	struct ResourceKeyHash
	{
		size_t operator()(const cGZPersistResourceKey key) const { return key.instance; }
	};
	// a part of the file that no record uses. The set keeps them in the order of their size (0x0096F12D compares +0x14 of the nodes).
	struct HoleRecord
	{
		HoleRecord() {}   // 0x0096D8B9 where it is not inlined
		HoleRecord(uint32_t position, uint32_t size) : position(position), size(size) {}
		bool operator<(const HoleRecord &other) const { return size < other.size; }

		uint32_t position;
		uint32_t size;
	};
	typedef std::hash_map<KeyTGI, RecordDataInfo, KeyTGIHash> RecordIndex;
	typedef std::multimap<cGZPersistResourceKey, cGZDBRecordPackedFile *> OpenRecordMap;
	typedef std::hash_map<cGZPersistResourceKey, uint32_t, ResourceKeyHash> CompressedRecordMap;   // to the size when decompressed (Mac: CompressedRecordData)
	typedef std::set<HoleRecord> HoleSet;   // insert: 0x0096F594, clear: 0x0096ED93

	cGZDBSegmentPackedFile();   // 0x0097212D

	// cIGZDBSegmentPackedFile
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // slot 0, 0x0096DF0A
	virtual uint32_t AddRef();   // slot 1, 0x0096DF2C
	virtual uint32_t Release();   // slot 2, 0x0096DF34
	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment();   // slot 3, 0x009CFA36
	virtual bool Init();   // slot 4, 0x0097932B
	virtual bool Shutdown();   // slot 5, 0x0096DF8D
	virtual uint32_t GetFileStartingOffset() const;   // slot 6, 0x009676D2
	virtual bool SetFileStartingOffset(uint32_t offset);   // slot 7, 0x0096DFD7
	virtual void GetPath(cIGZString &path) const;   // slot 8, 0x0096E980
	virtual bool SetPath(const cIGZString &path);   // slot 9, 0x0096DFF0
	virtual void GetCurrentUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);   // slot 10, 0x0096E02C
	virtual void GetNextUserVersion(uint32_t &majorVersion, uint32_t &minorVersion);   // slot 11, 0x0096E063
	virtual void SetNextUserVersion(uint32_t majorVersion, uint32_t minorVersion);   // slot 12, 0x0096E09A
	virtual bool SetFileBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);   // slot 13, 0x0096E112
	virtual bool SetHoleUseFlags(int32_t flags);   // slot 14, 0x0096E15F
	virtual void SetHoleCompactionMinimumRatio(float minRatio);   // slot 15, 0x0096E18B
	virtual bool IsRecordOpen(const cGZPersistResourceKey &key);   // slot 16, 0x0096F494
	virtual bool GetRecordAsIGZFile(cIGZPersistDBRecord *record, cIGZFile **outFile);   // slot 17, 0x0096ECC9
	virtual uint32_t GetRecordSizeRaw(const cGZPersistResourceKey &key);   // slot 18, 0x0096F7CD
	virtual uint32_t ReadRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);   // slot 19, 0x0097078F
	virtual uint32_t WriteRecordRaw(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);   // slot 20, 0x00971FE2
	virtual uint32_t GetRecordPosition(const cGZPersistResourceKey &key);   // slot 21, 0x0096F823
	virtual uint32_t GetUsedTypeCount();   // slot 22, 0x0096F879
	virtual uint32_t GetUsedGroupCount();   // slot 23, 0x0096F912
	virtual void EnableUsedTypeAndGroupCounting(bool enabled);   // slot 24, 0x00971481
	virtual uint32_t CopyDatabaseRecords(const cIGZString &otherPath, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // slot 25, 0x00972542
	virtual uint32_t CopyDatabaseRecords(cIGZPersistDBSegment *otherSegment, cIGZPersistResourceKeyFilter *filter, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // slot 26, 0x00970B4F
	virtual bool CompactDatabase();   // slot 27, 0x00972233
	virtual bool VerifyDatabase();   // slot 28, 0x0096E30D
	virtual bool EnableCompressionForAllRecords(bool value);   // slot 29, 0x0096E337
	virtual bool EnableCompressionByType(uint32_t type, bool value);   // slot 30, 0x009714FF
	virtual bool EnableCompressionByGroup(uint32_t group, bool value);   // slot 31, 0x00971543
	virtual bool GetRecordCompressed(const cGZPersistResourceKey &key);   // slot 32, 0x0096FA30
	virtual void SetRecordCompressed(const cGZPersistResourceKey &key, bool compress, uint32_t uncompressedSize);   // slot 33, 0x00971587
	virtual uint32_t GetCompressedRecordLength(const cGZPersistResourceKey &key);   // slot 34, 0x0096FFE3
	virtual bool AllocateSpace(uint32_t &position, uint32_t size);   // slot 35, 0x0096F4CE
	virtual bool FreeSpace(uint32_t position, uint32_t size);   // slot 36, 0x0096FDE2
	virtual bool ReallocateSpace(const cGZPersistResourceKey &key, uint32_t &unknown2, uint32_t unknown3);   // slot 37, 0x009378BC
	virtual bool GetFreeSpaceMetrics(uint32_t &unknown1, uint32_t &unknown2);   // slot 38, 0x0096F0C3

	// added after the interface
	virtual bool DoOpenRecordForWrite(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record);   // slot 39, 0x00971178
	virtual bool DoReadRecord(const cGZPersistResourceKey &key, const cIGZString &filename);   // slot 40, 0x0097060C
	virtual bool DoWriteRecord(const cGZPersistResourceKey &key, const cIGZString &filename);   // slot 41, 0x00971CC7
	virtual bool GetModificationTime(uint32_t &creationTime, uint32_t &modificationTime);   // slot 42, 0x0096E0CD
	virtual bool SeekAbsolute(int32_t position);   // slot 43, 0x0096E198
	virtual bool ReadFileSpan(void *data, uint32_t offset, uint32_t length);   // slot 44, 0x0096E1E5
	virtual bool ReadFileSpanWithCount(void *data, uint32_t offset, uint32_t &length);   // slot 45, 0x0096E246
	virtual bool WriteFileSpan(const void *data, uint32_t offset, uint32_t length);   // slot 46, 0x0096E2A7

	// cGZPersistDBSegment (Shutdown, GetPath, SetPath and Init without arguments lead to the functions above)
	virtual bool Init(uint32_t segmentID, const cIGZString &path, bool unknown2);   // slot 3, 0x0096DF60
	virtual bool Open(bool openRead, bool openWrite);   // slot 6, 0x00972A17
	virtual bool IsOpen() const;   // slot 7, 0x0096DFBD
	virtual bool Close();   // slot 8, 0x009710F2
	virtual bool Flush();   // slot 9, 0x00970193
	virtual uint32_t GetSegmentID() const;   // slot 14, 0x009D4714
	virtual bool SetSegmentID(const uint32_t &segmentID);   // slot 15, 0x0096DFC9
	virtual uint32_t GetRecordCount(cIGZPersistResourceKeyFilter *filter);   // slot 16, 0x0096ED23
	virtual uint32_t GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter);   // slot 18, 0x0096F9AB
	virtual ~cGZDBSegmentPackedFile();   // slot 30, 0x0097018B (body: 0x009700E5)
	virtual void FinalRelease();   // slot 31, 0x0096DF3C
	virtual bool DoTestForRecord(const cGZPersistResourceKey &key);   // slot 32, 0x0096F779
	virtual uint32_t DoGetRecordSize(const cGZPersistResourceKey &key);   // slot 33, 0x0097042E
	virtual bool DoOpenRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record, int32_t accessMode);   // slot 34, 0x009701FD
	virtual bool DoCreateNewRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record);   // slot 35, 0x009712D7
	virtual bool DoCloseRecord(cIGZPersistDBRecord *record);   // slot 36, 0x00971991
	virtual bool DoAbortRecord(cIGZPersistDBRecord *record);   // slot 37, 0x0096F3ED
	virtual bool DoDeleteRecord(const cGZPersistResourceKey &key);   // slot 38, 0x00971A55
	virtual uint32_t DoReadRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t &recordSize);   // slot 39, 0x009704BD
	virtual bool DoWriteRecord(const cGZPersistResourceKey &key, void *buffer, uint32_t recordSize);   // slot 40, 0x00971B1D

	bool VerifyHeaderRecordIntegrity();                                                                       // 0x0096E407
	bool VerifyHoleRecordIntegrity();                                                                         // 0x0096E49D
	bool WriteHeaderRecord();                                                                                 // 0x0096E37B
	static bool __stdcall CompressData(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096E4DC
	bool DecompressData(const uint8_t *data, uint32_t size, uint8_t *&decompressedData, uint32_t &decompressedSize);        // 0x0096E617
	bool DecompressRecord(uint32_t offset, uint32_t size, uint8_t *&data, uint32_t &decompressedSize);         // 0x0096E6F4
	void ReleaseOpenRecord(cIGZPersistDBRecord *record);                                                      // 0x0096E363
	bool WriteEmptyHeaderRecord();                                                                            // 0x0096E99A
	bool ShouldRecordBeCompressed(uint8_t *data, uint32_t size, uint8_t *&compressedData, uint32_t &compressedSize);   // 0x0096EA47
	bool ShouldCompactDatabase();                                                                             // 0x0096EF02
	bool WriteHoleRecord();                                                                                   // 0x0096EF83
	bool CloseOpenRecords();                                                                                  // 0x0096FA6B
	bool WriteIndexRecord();                                                                                  // 0x0096FB0F
	bool VerifyIndexRecordIntegrity();                                                                        // 0x0096FC95
	bool ReadHoleRecord();                                                                                    // 0x0096FCE8
	bool WriteCompressedSetRecord();                                                                          // 0x0096FE20
	bool ShouldRecordBeCompressed(const cGZPersistResourceKey &key, uint32_t size);                           // 0x0096FF01
	bool DecompressRecord(const cGZPersistResourceKey &key, uint8_t *&data, uint32_t &decompressedSize);      // 0x0096FF7E
	uint32_t GetCompressedValue(const cGZPersistResourceKey &key);                                            // 0x00970030 the size when decompressed, or -1 (Mac, by a similar body: GetDecompressedRecordLength)
	bool CopyDatabaseRecord(cIGZPersistDBSegment *segment, const cGZPersistResourceKey &key, bool copyFromSegmentToSelf, bool skipDeletingSourceRecord);   // 0x009708BE
	void AdjustUsedCounts(uint32_t type, uint32_t group, bool add);                                           // 0x0097139C (Mac, by a similar body: IncrementTypeAndGroupUse)
	bool WriteOpenRecord(cGZDBRecordPackedFile *record, const cGZPersistResourceKey &key);                    // 0x00971617 (Mac, by a similar body: WriteRecordInternal)
	bool ReadCompressedSetRecord();                                                                           // 0x009718B9
	uint32_t FindHeaderRecord();                                                                              // 0x009725FB
	bool ReadIndexRecord();                                                                                   // 0x00972761
	bool ReadHeaderRecord();                                                                                  // 0x00972999

protected:
	friend struct cGZDBSegmentPackedFileLayout;

	bool isInitialized;                        // +0x14
	uint32_t segmentID;                        // +0x18
	uint32_t openFlags;                        // +0x1C (1 readable, 2 writable)
	uint32_t unknown_0x20;                     // +0x20
	RecordIndex *recordIndex;                  // +0x24
	bool recordsChanged;                       // +0x28
	cRZString path;                            // +0x2C
	cRZFile file;                              // +0x40
	uint32_t fileStartingOffset;               // +0xC0
	uint32_t readBufferSize;                   // +0xC4 (starts as 0xFFFFFFFF)
	uint32_t writeBufferSize;                  // +0xC8 (starts as 0xFFFFFFFF)
	uint32_t nextUserVersionMajor;             // +0xCC
	uint32_t nextUserVersionMinor;             // +0xD0
	uint32_t unknown_0xD4;                     // +0xD4 (starts as 0x200)
	OpenRecordMap openRecords;                 // +0xD8
	tDBPFHeader header;                        // +0xE4
	int32_t holeUseFlags;                      // +0x144 (starts as 3)
	float holeCompactionMinimumRatio;          // +0x148 (starts as 0.15)
	HoleSet holes;                             // +0x14C
	bool holesChanged;                         // +0x158
	bool isCompacting;                         // +0x159 (set while CompactDatabase runs, 0x00972233)
	bool countingEnabled;                      // +0x15A
	tU32Set usedTypes;                         // +0x15C
	tU32Set usedGroups;                        // +0x170
	bool compressedRecordsChanged;             // +0x184
	bool compressAllRecords;                   // +0x185 (starts as true)
	tU32Set compressedTypes;                   // +0x188
	tU32Set compressedGroups;                  // +0x19C
	CompressedRecordMap compressedRecords;     // +0x1B0
	void *recordBuffer;                        // +0x1C4 (0x800 bytes, made by DecompressRecord for small records)
};

// (checked when the header is compiled)
struct cGZDBSegmentPackedFileLayout
{
	typedef char AtIsInitialized[offsetof(cGZDBSegmentPackedFile, isInitialized) == 0x14 ? 1 : -1];
	typedef char AtSegmentID[offsetof(cGZDBSegmentPackedFile, segmentID) == 0x18 ? 1 : -1];
	typedef char AtOpenFlags[offsetof(cGZDBSegmentPackedFile, openFlags) == 0x1C ? 1 : -1];
	typedef char AtUnknown_0x20[offsetof(cGZDBSegmentPackedFile, unknown_0x20) == 0x20 ? 1 : -1];
	typedef char AtRecordIndex[offsetof(cGZDBSegmentPackedFile, recordIndex) == 0x24 ? 1 : -1];
	typedef char AtRecordsChanged[offsetof(cGZDBSegmentPackedFile, recordsChanged) == 0x28 ? 1 : -1];
	typedef char AtPath[offsetof(cGZDBSegmentPackedFile, path) == 0x2C ? 1 : -1];
	typedef char AtFile[offsetof(cGZDBSegmentPackedFile, file) == 0x40 ? 1 : -1];
	typedef char AtFileStartingOffset[offsetof(cGZDBSegmentPackedFile, fileStartingOffset) == 0xC0 ? 1 : -1];
	typedef char AtReadBufferSize[offsetof(cGZDBSegmentPackedFile, readBufferSize) == 0xC4 ? 1 : -1];
	typedef char AtWriteBufferSize[offsetof(cGZDBSegmentPackedFile, writeBufferSize) == 0xC8 ? 1 : -1];
	typedef char AtNextUserVersionMajor[offsetof(cGZDBSegmentPackedFile, nextUserVersionMajor) == 0xCC ? 1 : -1];
	typedef char AtNextUserVersionMinor[offsetof(cGZDBSegmentPackedFile, nextUserVersionMinor) == 0xD0 ? 1 : -1];
	typedef char AtUnknown_0xD4[offsetof(cGZDBSegmentPackedFile, unknown_0xD4) == 0xD4 ? 1 : -1];
	typedef char AtOpenRecords[offsetof(cGZDBSegmentPackedFile, openRecords) == 0xD8 ? 1 : -1];
	typedef char AtHeader[offsetof(cGZDBSegmentPackedFile, header) == 0xE4 ? 1 : -1];
	typedef char AtHoleUseFlags[offsetof(cGZDBSegmentPackedFile, holeUseFlags) == 0x144 ? 1 : -1];
	typedef char AtHoleCompactionMinimumRatio[offsetof(cGZDBSegmentPackedFile, holeCompactionMinimumRatio) == 0x148 ? 1 : -1];
	typedef char AtHoles[offsetof(cGZDBSegmentPackedFile, holes) == 0x14C ? 1 : -1];
	typedef char AtHolesChanged[offsetof(cGZDBSegmentPackedFile, holesChanged) == 0x158 ? 1 : -1];
	typedef char AtIsCompacting[offsetof(cGZDBSegmentPackedFile, isCompacting) == 0x159 ? 1 : -1];
	typedef char AtCountingEnabled[offsetof(cGZDBSegmentPackedFile, countingEnabled) == 0x15A ? 1 : -1];
	typedef char AtUsedTypes[offsetof(cGZDBSegmentPackedFile, usedTypes) == 0x15C ? 1 : -1];
	typedef char AtUsedGroups[offsetof(cGZDBSegmentPackedFile, usedGroups) == 0x170 ? 1 : -1];
	typedef char AtCompressedRecordsChanged[offsetof(cGZDBSegmentPackedFile, compressedRecordsChanged) == 0x184 ? 1 : -1];
	typedef char AtCompressAllRecords[offsetof(cGZDBSegmentPackedFile, compressAllRecords) == 0x185 ? 1 : -1];
	typedef char AtCompressedTypes[offsetof(cGZDBSegmentPackedFile, compressedTypes) == 0x188 ? 1 : -1];
	typedef char AtCompressedGroups[offsetof(cGZDBSegmentPackedFile, compressedGroups) == 0x19C ? 1 : -1];
	typedef char AtCompressedRecords[offsetof(cGZDBSegmentPackedFile, compressedRecords) == 0x1B0 ? 1 : -1];
	typedef char AtRecordBuffer[offsetof(cGZDBSegmentPackedFile, recordBuffer) == 0x1C4 ? 1 : -1];
	typedef char Size[sizeof(cGZDBSegmentPackedFile) == 0x1C8 ? 1 : -1];
	typedef char BaseSize[sizeof(cGZPersistDBSegment) == 0x10 ? 1 : -1];
};

#endif
