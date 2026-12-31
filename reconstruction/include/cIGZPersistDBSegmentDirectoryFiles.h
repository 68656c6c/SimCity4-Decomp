#ifndef SC4_CIGZPERSISTDBSEGMENTDIRECTORYFILES_H
#define SC4_CIGZPERSISTDBSEGMENTDIRECTORYFILES_H
// cIGZPersistDBSegmentDirectoryFiles (IID 0x856C8CF7): 25 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistDBSegment;
class cIGZPersistRESIDtoExtensionMap;
class cIGZString;

class cIGZPersistDBSegmentDirectoryFiles : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment() = 0;   // slot 3
	virtual bool Init() = 0;   // slot 5
	virtual bool Shutdown() = 0;
	virtual bool Init(uint32_t segmentID, const cIGZString &path, bool unknown) = 0;   // slot 4
	virtual bool IsOpen() const = 0;
	virtual void GetDirectory(cIGZString &path) const = 0;
	virtual bool SetDirectory(const cIGZString &path) = 0;
	virtual void SetDefaultGroupId(uint32_t groupId) = 0;   // slot 10
	virtual uint32_t GroupId() const = 0;
	virtual cIGZPersistRESIDtoExtensionMap *ExtensionMap() = 0;
	virtual bool GetRESIDtoExtensionMap(cIGZPersistRESIDtoExtensionMap **ppMap) = 0;
	virtual bool AddExtensionAssociation(uint32_t typeId, const cIGZString &extension) = 0;
	virtual void SetAllowedIDPositions(bool prefix, bool suffix) = 0;
	virtual void SetAllowTextAsKey(bool allow) = 0;
	virtual bool GetFileNameFromKey(const cGZPersistResourceKey &key, cIGZString &outFileName) = 0;
	virtual bool GetFilePathFromKey(const cGZPersistResourceKey &key, cIGZString &outFilePath) = 0;
	virtual bool GetKeyFromFileName(const cIGZString &stem, const cIGZString &ext, cGZPersistResourceKey &outKey) = 0;
	virtual bool IsFileNameValid(const cIGZString &fileName) = 0;   // slot 20
	virtual bool GenerateNewKey(uint32_t typeId, cGZPersistResourceKey &outKey) = 0;
	virtual uint32_t EnumerateRecordFiles(cIGZString **outFileNames, uint32_t maxCount) = 0;
	virtual bool GetFileChangeDetection() const = 0;
	virtual bool SetFileChangeDetection(bool enable, uint32_t intervalSeconds) = 0;
};

#endif
