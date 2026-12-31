// flags: o1
// cGZDBSegmentDirectoryFiles (class id 0xA079CE1B, interface 0x856C8CF7;
// Mac name): a database segment that serves the files of one directory as
// records. Primary base (+0) is cIGZPersistDBSegmentDirectoryFiles (vtable
// 0x00AD93A0), second base (+4) is cGZPersistDBSegment_0097AE9E (vtable 0x00AD92F8).
// Members: +0x14 open, +0x1C access flags, +0x20 directory (cRZString),
// +0x38 default group, +0x3C segment id, +0x40..0x42 filename options, +0x44
// the type-to-extension map, +0x54/+0x58 record maps, +0x64 change detection.
// Names are partly inferred.
// Init (0x0097AE9E) with the declarations of F185_dirfiles.cpp; the copy and
// std::string constructors of cRZString are inline here (the original drops the
// destructor's vptr store on the strings built with them).
#include "gzcom.h"
#include <string>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "cRZString.h"
#include "cIGZPersistDBRecord.h"
#include "cExtMap.h"
#include "cIDirFiles.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cRZSyncObj.h"
#include "tOpenRecordMap.h"

class cIGZPersistResourceKeyFilter_0097AE9E;
class cIGZPersistResourceKeyList_0097AE9E;








// (the original expands this at five sites)
__forceinline uint32_t HexAt_0097AE9E(const char *p)
{
	cRZString t(p, 8);
	return strtoul(t.ToChar(), 0, 16);
}

class cIGZPersistDBSegment_0097AE9E : public cIGZUnknown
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
	virtual uint32_t GetSegmentID_0097AE9E() const = 0;
	virtual bool SetSegmentID_0097AE9E(uint32_t const &id) = 0;
	virtual uint32_t GetRecordCount_0097AE9E(cIGZPersistResourceKeyFilter_0097AE9E *filter) = 0;
	virtual uint32_t GetResourceKeyList_0097AE9E(cIGZPersistResourceKeyList_0097AE9E *list, cIGZPersistResourceKeyFilter_0097AE9E *filter) = 0;
	virtual uint32_t GetResourceKeyList_0097AE9E(cIGZPersistResourceKeyList_0097AE9E &list) = 0;
	virtual bool TestForRecord_0097AE9E(cGZPersistResourceKey const &key) = 0;
	virtual int32_t GetRecordSize_0097AE9E(cGZPersistResourceKey const &key) = 0;
	virtual bool OpenRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags) = 0;
	virtual bool CreateNewRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out) = 0;
	virtual bool CloseRecord_0097AE9E(cIGZPersistDBRecord *record) = 0;
	virtual bool CloseRecord_0097AE9E(cIGZPersistDBRecord **record) = 0;
	virtual bool AbortRecord_0097AE9E(cIGZPersistDBRecord *record) = 0;
	virtual bool AbortRecord_0097AE9E(cIGZPersistDBRecord **record) = 0;
	virtual bool DeleteRecord_0097AE9E(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t ReadRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool WriteRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen) = 0;
};

class cGZPersistDBSegment_0097AE9E : public cIGZPersistDBSegment_0097AE9E
{
public:
	cGZPersistDBSegment_0097AE9E();   // 0x00976179
	virtual ~cGZPersistDBSegment_0097AE9E();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Lock();
	virtual bool Unlock();

	virtual uint32_t GetResourceKeyList_0097AE9E(cIGZPersistResourceKeyList_0097AE9E *list, cIGZPersistResourceKeyFilter_0097AE9E *filter);
	virtual uint32_t GetResourceKeyList_0097AE9E(cIGZPersistResourceKeyList_0097AE9E &list);

	virtual bool TestForRecord_0097AE9E(cGZPersistResourceKey const &key);
	virtual int32_t GetRecordSize_0097AE9E(cGZPersistResourceKey const &key);
	virtual bool OpenRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out, uint32_t flags);
	virtual bool CreateNewRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **out);
	virtual bool CloseRecord_0097AE9E(cIGZPersistDBRecord *record);
	virtual bool CloseRecord_0097AE9E(cIGZPersistDBRecord **recordPtr);
	virtual bool AbortRecord_0097AE9E(cIGZPersistDBRecord *record);
	virtual bool AbortRecord_0097AE9E(cIGZPersistDBRecord **recordPtr);
	virtual bool DeleteRecord_0097AE9E(cGZPersistResourceKey const &key);
	virtual uint32_t ReadRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool WriteRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t length);

	virtual void FinalRelease_0097AE9E();

	virtual bool DoTestForRecord_0097AE9E(cGZPersistResourceKey const &key) = 0;
	virtual int32_t DoGetRecordSize_0097AE9E(cGZPersistResourceKey const &key) = 0;
	virtual bool DoOpenRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags) = 0;
	virtual bool DoCreateNewRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr) = 0;
	virtual bool DoCloseRecord_0097AE9E(cIGZPersistDBRecord *record) = 0;
	virtual bool DoAbortRecord_0097AE9E(cIGZPersistDBRecord *record) = 0;
	virtual bool DoDeleteRecord_0097AE9E(cGZPersistResourceKey const &key) = 0;
	virtual uint32_t DoReadRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t &length) = 0;
	virtual bool DoWriteRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t length) = 0;

protected:
	uint32_t refCount;                    // +0x04
	cRZCriticalSection criticalSection;   // +0x08
};


class tWatcher_0097AE9E
{
public:
	tWatcher_0097AE9E(cRZString *path, int a, int b, int c);   // 0x0091BD31
	~tWatcher_0097AE9E();   // 0x0091B2F7
	char d[0x34];
};

class tRandomObj_0097AE9E
{
public:
	tRandomObj_0097AE9E(int seed);   // 0x00913A5C
	char d[0xC];
};

// Service lookup smart pointer (constructor 0x00456A30 queries the framework for
// the file change service, destructor 0x00456A60 releases) -- names inferred
class cIFileSvc_0097AE9E : public cIGZUnknown
{
public:
	virtual void s3_0097AE9E(); virtual void s4_0097AE9E(); virtual void s5_0097AE9E(); virtual void s6_0097AE9E();
	virtual bool Subscribe(const void *id, void *callback, void *context);   // +0x1C
};
struct cFileSvcRef_0097AE9E
{
	cIFileSvc_0097AE9E *p;
	cFileSvcRef_0097AE9E();     // 0x00456A30
	~cFileSvcRef_0097AE9E();    // 0x00456A60
};
extern char gDirChangeId_0097AE9E[];                     // 0x00A870A8
void __cdecl DirChangeCb_0097AE9E(void *a, uint32_t b, void *context);   // 0x0097AD40

// Service pointers used by Init (names inferred): the data directory provider
// (0x004DE430 / 0x004DE460) and the language manager (0x00610800 / 0x00610830)
class cIDataDirSvc_0097AE9E : public cIGZUnknown
{
public:
	virtual void s3_0097AE9E(); virtual void s4_0097AE9E(); virtual void s5_0097AE9E(); virtual void s6_0097AE9E();
	virtual const char *DataDirectory();   // +0x1C
};
struct cDataDirSvcRef_0097AE9E
{
	cIDataDirSvc_0097AE9E *p;
	cDataDirSvcRef_0097AE9E();    // 0x004DE430
	~cDataDirSvcRef_0097AE9E();   // 0x004DE460
};
class cILanguageSvc_0097AE9E : public cIGZUnknown
{
public:
	virtual void s3_0097AE9E(); virtual void s4_0097AE9E(); virtual void s5_0097AE9E(); virtual void s6_0097AE9E();
	virtual void s7_0097AE9E(); virtual void s8_0097AE9E(); virtual void s9_0097AE9E(); virtual void s10_0097AE9E();
	virtual void s11_0097AE9E(); virtual void s12_0097AE9E(); virtual void s13_0097AE9E(); virtual void s14_0097AE9E();
	virtual bool GetLanguageDirectory(cIGZString &out, uint32_t language);   // +0x3C
};
struct cLanguageSvcRef_0097AE9E
{
	cILanguageSvc_0097AE9E *p;
	cLanguageSvcRef_0097AE9E();    // 0x00610800
	~cLanguageSvcRef_0097AE9E();   // 0x00610830
};

class cDirFiles_0097AE9E : public cIDirFiles, public cGZPersistDBSegment_0097AE9E
{
public:
	virtual bool SetSegmentID_0097AE9E(uint32_t const &id);
	virtual uint32_t GetRecordCount_0097AE9E(cIGZPersistResourceKeyFilter_0097AE9E *filter);
	virtual uint32_t GetResourceKeyList_0097AE9E(cIGZPersistResourceKeyList_0097AE9E *list, cIGZPersistResourceKeyFilter_0097AE9E *filter);
	virtual bool DoTestForRecord_0097AE9E(cGZPersistResourceKey const &key);
	virtual bool DoOpenRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t flags);
	virtual bool DoCreateNewRecord_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool DoCloseRecord_0097AE9E(cIGZPersistDBRecord *record);
	virtual bool DoAbortRecord_0097AE9E(cIGZPersistDBRecord *record);
	virtual bool DoDeleteRecord_0097AE9E(cGZPersistResourceKey const &key);
	virtual int32_t DoGetRecordSize_0097AE9E(cGZPersistResourceKey const &key);

	cDirFiles_0097AE9E();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FinalRelease_0097AE9E();
	virtual ~cDirFiles_0097AE9E();
	virtual cIGZPersistDBSegment *AsIDBSegment();
	virtual uint32_t GroupId() const;
	virtual bool GetRESIDtoExtensionMap(cIGZPersistRESIDtoExtensionMap **ppMap);
	virtual uint32_t DoReadRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t &length);
	virtual bool DoWriteRecord_0097AE9E(cGZPersistResourceKey const &key, void *data, uint32_t length);
	virtual bool Open(bool readable, bool writable);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual bool Flush();
	virtual uint32_t GetSegmentID_0097AE9E() const;
	virtual bool Init();
	virtual bool Init(uint32_t segmentID, cIGZString const *path, bool allowOpen);
	virtual bool Shutdown();
	void StartBackgroundThread_0097AE9E();   // 0x009796FC
	void CloseOpenRecords_0097AE9E();        // 0x00979AD2

	virtual void GetPath(cIGZString &out) const;
	virtual bool SetPath(cIGZString const &p);
	virtual cIGZString *Path();
	virtual void *ExtensionMap();
	virtual void SetDefaultGroupId(uint32_t groupId);
	virtual bool AddExtensionAssociation(uint32_t typeId, cIGZString const &extension);
	virtual void SetAllowedIDPositions(bool prefix, bool suffix);
	virtual void SetAllowTextAsKey(bool allow);
	virtual bool GetFileChangeDetection() const;
	virtual bool SetFileChangeDetection(bool enable, uint32_t intervalSeconds);
	virtual bool GetFileNameFromKey(cGZPersistResourceKey const &key, cIGZString &out);
	virtual bool GetFilePathFromKey(cGZPersistResourceKey const &key, cIGZString &out);
	virtual bool GetKeyFromFileName(cIGZString const &stem, cIGZString const &ext, cGZPersistResourceKey &outKey);
	virtual bool IsFileNameValid(cIGZString const &fileName);
	virtual bool GenerateNewKey(uint32_t typeId, cGZPersistResourceKey &outKey);
	virtual uint32_t EnumerateRecordFiles(cIGZString **outFileNames, uint32_t maxCount);
	virtual bool V25_0097AE9E();                 // 0x0097A926
	virtual bool DoOpenRecordForWrite_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr);
	virtual bool OpenRecordInternal_0097AE9E(cGZPersistResourceKey const &key, cIGZPersistDBRecord **outPtr, uint32_t mode);
	virtual bool V28_0097AE9E();                 // 0x0097B813
	virtual bool V29_0097AE9E();                 // 0x0097B9DF
	virtual bool getFileNameFromKey_0097AE9E(cGZPersistResourceKey const *key, cIGZString *name, cIGZString *ext);
	virtual bool createFileNameFromKey_0097AE9E(cGZPersistResourceKey const *key, cIGZString *name, cIGZString *ext);
private:
	bool open;              // +0x10 (abs +0x14)
	bool flag11;
	bool flag12;
	uint32_t dword14;
	uint32_t access;        // +0x18 (abs +0x1C)
	cRZString path;         // +0x1C (abs +0x20)
	tWatcher_0097AE9E *watcher;      // +0x30 (abs +0x34)
	uint32_t defaultGroup;  // +0x34 (abs +0x38)
	uint32_t segmentId;     // +0x38 (abs +0x3C)
	bool allowPrefix;       // +0x3C (abs +0x40)
	bool allowSuffix;
	bool allowText;
	char pad3F;
	cExtMap extMap;         // +0x40 (abs +0x44)
	tOpenRecordMap recMap;  // +0x54 (abs +0x58)
	bool changeDetect;      // +0x60 (abs +0x64)
	uint32_t interval;      // +0x64 (abs +0x68)
	cRZSyncObj sync;        // +0x68 (abs +0x6C)
	tRandomObj_0097AE9E random;      // +0x94 (abs +0x98)
};

#pragma code_seg(".text$0097AE9E")
bool cDirFiles_0097AE9E::Init(uint32_t segmentID, cIGZString const *dirPath, bool allowOpen)
{
	bool result = false;
	if (!open)
	{
		open = true;
		flag11 = true;
		flag12 = false;
		SetSegmentID_0097AE9E(segmentID);
		((cIGZString &)path) = *dirPath;
		cFileSvcRef_0097AE9E svc;
		if (svc.p && !svc.p->Subscribe(gDirChangeId_0097AE9E, (void *)DirChangeCb_0097AE9E, (cIDirFiles *)this))
			return false;
		if (path.find("%DataDirectory%", 0) < path.size())
		{
			cDataDirSvcRef_0097AE9E dataSvc;
			if (dataSvc.p)
			{
				cRZString dataDir_0097AE9E(dataSvc.p->DataDirectory());
				path.SplitToken("%DataDirectory%");
				path = dataDir_0097AE9E + path;
			}
		}
		if (path.find("%Language%", 0) < path.size())
		{
			cLanguageSvcRef_0097AE9E languageSvc;
			if (languageSvc.p)
			{
				cRZString languageDir;
				cRZString head_0097AE9E(path.SplitToken("%Language%"));
				languageSvc.p->GetLanguageDirectory(languageDir, 0);
				path = head_0097AE9E + languageDir + path;
			}
		}
		if (!SetPath(path) || !(result = Open(true, true)))
			Shutdown();
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
