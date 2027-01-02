// flags: o1
// An INI-style settings file over a cIGZFile (vtable 0x00ACF150; a derived
// class has 0x00AD23B8): "[section]" lines and "key = value" entries. The
// class name and the method names are not known. Its containers are declared
// opaquely: their members are game-code template instantiations.
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <string>
#include "gzcom.h"
#include "cRZFile.h"
#include "cRZIniFileSections.h"
#include "cRZIniFile.h"
#include "cRZIniFileEntries.h"

extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);
void RZBinaryToHex(const void *data, uint32_t size, char *hex);        // 0x0090FEF4
bool ConvertASCIIArrayToBinaryData(const char *hex, uint32_t length, void *data);   // 0x0090FF33

#pragma code_seg(".text$0091C574")
bool cRZIniFile::SetFile(cIGZFile *newFile)
{
	if (newFile != file)
	{
		Close();
		if (newFile)
			newFile->AddRef();
		if (file)
			file->Release();
		file = newFile;
		if (!newFile)
		{
			file = (cIGZFile *)new cRZFile;
			file->AddRef();
			file->SetPath(path);
		}
	}
	return true;
}

#pragma code_seg(".text$0091C699")
bool cRZIniFile::SetLeaveFileOpenBetweenOperations(bool value)
{
	if (flag18 != value)
	{
		flag18 = value;
		if (!value)
			Close();
	}
	return true;
}

#pragma code_seg(".text$0091CB95")
void cRZIniFile::SetPath(const cRZString &newPath)
{
	if (dirty)
		Close();
	path = newPath;
}

#pragma code_seg(".text$0091CDE3")
cRZIniFile::~cRZIniFile()
{
	if (file->IsOpen())
		file->Close();
	if (file)
	{
		file->Release();
		file = NULL;
	}
}

#pragma code_seg(".text$0091CE29")
bool cRZIniFile::Close()
{
	if (file->IsOpen())
		file->Close();
	sections.clear();
	dirty = false;
	return true;
}

#pragma code_seg(".text$0091CE6E")
cRZIniFile::cRZIniFile() : flag18(true), dirty(false), file(NULL), flag38(false)
{
	file = (cIGZFile *)new cRZFile;
	file->AddRef();
}

#pragma code_seg(".text$0091CEE3")
cRZIniFile::cRZIniFile(const cRZString &newPath) : path(newPath), flag18(true), dirty(false), file(NULL)
{
	file = (cIGZFile *)new cRZFile(newPath);
	file->AddRef();
}

#pragma code_seg(".text$0091CF46")
cRZIniFile::cRZIniFile(cIGZFile *newFile) : flag18(true), dirty(false)
{
	file = newFile;
	if (!file)
		file = (cIGZFile *)new cRZFile;
	file->AddRef();
}

#pragma code_seg(".text$0091C6B3")
bool cRZIniFile::WriteNumber(const cRZString &section, const cRZString &key, int value)
{
	if (section.size() && key.size())
	{
		cRZString text;
		RZStringSprintf(&text, "%ld", value);
		return WriteEntry(section, key, text);
	}
	return false;
}

// (binary data is stored as hexadecimal text)
#pragma code_seg(".text$0091C722")
bool cRZIniFile::WriteBinaryEntry(const cRZString &section, const cRZString &key, const void *data, uint32_t size)
{
	bool result = false;
	if (section.size() && key.size())
	{
		char *hex = new char[size * 2 + 1];
		RZBinaryToHex(data, size, hex);
		hex[size * 2] = 0;
		bool stored;
		{
			cRZString text(hex);
			stored = WriteEntry(section, key, text);
		}
		if (stored)
			result = true;
		delete[] hex;
	}
	return result;
}

#pragma code_seg(".text$0091C7B5")
uint32_t cRZIniFile::ReadBinaryEntry(const cRZString &section, const cRZString &key, void **data)
{
	cRZString text;
	if (ReadEntry(section, key, text))
	{
		*data = new char[text.size() / 2];
		if (!ConvertASCIIArrayToBinaryData(text.data(), text.size(), *data))
		{
			delete[] (char *)*data;
			*data = NULL;
			return 0;
		}
	}
	return text.size() / 2;
}

#pragma code_seg(".text$0091C84F")
uint32_t cRZIniFile::ReadBinaryEntry(const cRZString &section, const cRZString &key, void *data, uint32_t size)
{
	cRZString text;
	if (ReadEntry(section, key, text))
	{
		uint32_t length = size * 2;
		if (length > text.size())
			length = text.size();
		if (ConvertASCIIArrayToBinaryData(text.data(), length, data))
			return length / 2;
		return 0;
	}
	return 0;
}

#pragma code_seg(".text$0091C8D2")
bool cRZIniFile::ReadNumber(const cRZString &section, const cRZString &key, int *value)
{
	cRZString text;
	if (ReadEntry(section, key, text) && sscanf(text.data(), "%ld", value) == 1)
		return true;
	return false;
}

// (section names are not case-sensitive)
#pragma code_seg(".text$0091C95A")
bool cRZIniFile::SectionExists(const cIGZString &section)
{
	if (!dirty && !LoadSectionNames(false))
		return false;
	cRZString name(section);
	name.MakeLower();
	if (!flag18)
		Close();
	void *end = sections.header;
	return sections.find(name) != end;
}

// (Open, 0x0091C5DB, is a near miss: the original keeps the access mode in ebx)

#pragma code_seg()
