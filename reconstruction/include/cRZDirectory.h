#ifndef SC4_CRZDIRECTORY_H
#define SC4_CRZDIRECTORY_H

#include <list>
#include "cRZString.h"

class cRZDirectory
{
public:
	cRZDirectory(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x0091BD31
	~cRZDirectory();   // 0x0091B2F7

	bool ChangeDirectory(const cRZString &path, bool readDirEntriesImmediately);               // 0x0091BCAD
	void SetNewDirectoryEntryFilter(const cRZString &filter, bool readDirEntriesImmediately);  // 0x0091BCD7
	bool ReadDirectoryFileEntriesIntoStringList(std::list<cRZString> &list);                   // 0x0091B9C7
	bool ReadDirectoryDirectoryEntriesIntoStringList(std::list<cRZString> &list, uint32_t flags);   // 0x0091B9D5
	static void AlphabetizeEntryList(std::list<cRZString> &list);                              // 0x0091AE1E
	cRZString GetDirectoryPath() const { return path; }   // (expanded: copies the string at +0x08)

	static bool DoesDirectoryExist(const cRZString &path);   // 0x0091B6CA
	static bool MakeDirectoryTree(const cRZString &path);    // 0x0091B738

protected:
	void *dirEntries;            // +0x00 (std::list<cRZDirectoryEntry>)
	uint32_t entryCount;         // +0x04
	cRZString path;              // +0x08
	cRZString entryFilter;       // +0x1C
	bool includeCurrentDotDir;   // +0x30
	bool includeParentDotDir;    // +0x31
};

#endif
