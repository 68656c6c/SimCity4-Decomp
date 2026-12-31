#ifndef SC4_CRZTEXTFILE_H
#define SC4_CRZTEXTFILE_H
// cRZTextFile, from src/o1/cRZTextFile/RZTextFile.cpp.
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZFile.h"
#include "cRZString.h"
#include <string>

// cRZTextFile (inferred name): a cRZFile that recognises a UTF-16 byte order
// mark when opened and reads and writes whole lines.
class cRZTextFile : public cRZFile
{
public:
	cRZTextFile();
	cRZTextFile(const cIGZString &pathStr);
	cRZTextFile(const char *pathCStr);
	virtual ~cRZTextFile();

	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);

	bool WriteLine(const void *data, uint32_t byteCount);
	bool ReadLine(cIGZString &line);
	bool ReadLine(void *buffer, uint32_t *size);

protected:
	int32_t encoding;                           // +0x80 (2 = UTF-16)
	bool hasByteOrderMark;                      // +0x84
	std::string narrowLine;                     // +0x88
	std::basic_string<unsigned short> wideLine; // +0x94
	cRZString lineString;                       // +0xA0
};

#endif
