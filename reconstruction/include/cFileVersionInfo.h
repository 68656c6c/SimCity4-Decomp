#ifndef SC4_CFILEVERSIONINFO_H
#define SC4_CFILEVERSIONINFO_H

#include "cRZString.h"

class cFileVersionInfo
{
public:
	cFileVersionInfo();
	virtual ~cFileVersionInfo();

	void Load();
	int GetVersionPart(int index);   // 0x008916AB
	bool GetPath(cRZString *p);
	bool GetFileDescription(cRZString *out);
	bool GetFileVersion(cRZString *out);
	bool GetDebugVersion(cRZString *out);

	cRZString path;        // +0x04
	uint32_t m18;          // +0x18
	char *buffer;          // +0x1C
	unsigned short *info;  // +0x20 (VarFileInfo translation: language, code page)
};

#endif
