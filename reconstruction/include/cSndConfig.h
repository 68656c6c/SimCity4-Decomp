#ifndef SC4_CSNDCONFIG_H
#define SC4_CSNDCONFIG_H

#include <set>
#include "cIGZSoundConfig.h"
#include "cRZIniFile.h"
#include "cRZString.h"

class cIGZFile;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cHitIniFile.
class cSndConfig : public cRZIniFile, public cIGZSoundConfig
{
public:
	cSndConfig();
	cSndConfig(cIGZFile *file);
	virtual ~cSndConfig();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool EnumDefaultEntries();
	virtual bool InitDBSegments();
	virtual bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);
	virtual bool SetPath(const cIGZString &path);
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);
	using cRZIniFile::SetPath;

	bool AddDataBlock(const cIGZString &path);
	bool InitTrackDataBlocks();
	bool InitHitManTypeGroups();
	bool LoadSndDataSourceCreators();
	bool InitSndCreators();
	bool InitResourceFactories();
	bool InitPackedDBSegments();
	bool ProcessDBSegmentDirectoryFilesEntry(uint32_t id, cRZString &text);
	bool ProcessPackedDBSegmentEntry(uint32_t key, const cRZString &text);
	bool ProcessDBSegmentsEntryCreate(uint32_t key, const cIGZString &clsidText);

private:
	uint32_t refCount;          // +0x40
	std::set<uint32_t> ids;     // +0x44
	bool flag50;                // +0x50
	cRZString name;             // +0x54
};

#endif
