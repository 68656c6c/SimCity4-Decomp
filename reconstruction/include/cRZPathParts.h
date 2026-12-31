#ifndef SC4_CRZPATHPARTS_H
#define SC4_CRZPATHPARTS_H

#include "cRZString.h"

class cRZPathParts
{
public:
	cRZPathParts(const cRZString &path);
	~cRZPathParts();   // 0x0043AF80

	const cRZString &GetNameRaw();
	bool Parse(const cRZString &path);
	const cRZString &GetName();
	const cRZString &GetExtension();
	const cRZString &GetDirectory();
	const cRZString &GetDrive();
	bool SetName(const cRZString &name, bool split);
	bool SetExtension(const cRZString &extension, bool split);
	void Build(uint8_t parts);
	cRZString GetFullPath();
	cRZString GetDriveAndDirectory();
	cRZString GetNameAndExtension();

protected:
	// (they do not use the object)
	void EnsureLeadingDot(cRZString *text);
	void EnsureSeparators(cRZString *text);
	void EnsureDrive(cRZString *text);
	const cRZString &NameInline() { return name; }   // (GetNameRaw, expanded)

	cRZString drive;       // +0x00
	cRZString directory;   // +0x14
	cRZString name;        // +0x28
	cRZString extension;   // +0x3c
	cRZString full;        // +0x50
};

#endif
