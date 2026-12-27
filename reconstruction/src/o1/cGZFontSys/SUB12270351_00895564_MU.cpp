// flags: o1
// cGZFontSys_00895564::AddFont: finds the font file (as given, else in the Fonts folder of the Windows directory), reads its family
// name and style and registers it under its full path (map at +0x40) and its lower-case family name (set at +0x28).
// Names inferred.
#include <string.h>
#include <string>
#include <list>
#include <map>
#include <set>
#include "cIGZString.h"
#include "cRZString.h"

extern "C" __declspec(dllimport) unsigned int __stdcall GetWindowsDirectoryA_00895564(char *buffer, unsigned int size);
bool FileExists(const cRZString &path);   // 0x00919E96
void TextToString_00895564(const char *src, uint32_t length, int encoding, cRZString *dst);   // 0x00911358
void StringToEncoding_00895564(const cRZString &src, cRZString *dst, int encoding);   // 0x0091152F
bool IsPathSeparator_00895564(char c);   // 0x005F8FE0

class cGZFontRes_00895564;
typedef std::pair<cGZFontRes_00895564 *, uint32_t> tFontRef_00895564;   // resource, flags
typedef std::list<tFontRef_00895564> tFontRefList_00895564;

struct cFontEntry_00895564
{
	tFontRefList_00895564 refs;
	cRZString family;
	uint32_t style;
	uint32_t kind;
	uint32_t fileType;
};

struct cFontFileInfo_00895564
{
	char pad_0x00[0x5c];
	int field_0x5c;
};

class cFontFile_00895564
{
public:
	cFontFile_00895564();                                    // 0x00897FED
	~cFontFile_00895564();                                   // 0x00897E36
	bool Open(const cRZString &path);               // 0x00898CD9
	void GetFamilyName(cRZString *name, int full);  // 0x0089801E
	uint32_t GetStyle();                            // 0x0089883F

	char pad_0x00[8];
	cFontFileInfo_00895564 *info;
	char pad_0x0c[0x28];
};

typedef std::map<cRZString, cFontEntry_00895564> tFontMap_00895564;
typedef std::set<cRZString> tNameSet_00895564;

class cGZFontSys_00895564
{
public:
	bool AddFont(const cIGZString &path);
	uint32_t GetFileType_00895564(const cRZString &path);    // 0x0089433C

	char pad_0x00[0x28];
	tNameSet_00895564 families;
	char pad_0x34[0xc];
	tFontMap_00895564 fonts;
};

#pragma code_seg(".text$00895564")
bool cGZFontSys_00895564::AddFont(const cIGZString &path)
{
	bool added = false;
	cRZString fullPath_00895564(path);
	bool isNew = fonts.find(cRZString(fullPath_00895564)) == fonts.end();
	if (isNew)
	{
		if (!FileExists(fullPath_00895564))
		{
			char directory[0x200];
			unsigned int length = GetWindowsDirectoryA_00895564(directory, sizeof(directory));
			if (length > 0 && length <= sizeof(directory))
			{
				TextToString_00895564(directory, strlen(directory), -1, &fullPath_00895564);
				if (!IsPathSeparator_00895564(fullPath_00895564.end()[-1]))
					fullPath_00895564.push_back('\\');
				fullPath_00895564.append("Fonts");
				fullPath_00895564.push_back('\\');
				fullPath_00895564.append(path.Data(), path.Strlen());
			}
		}
		if (FileExists(fullPath_00895564))
		{
			cRZString encodedPath;
			StringToEncoding_00895564(fullPath_00895564, &encodedPath, -1);
			cRZString family;
			uint32_t kind = 1;
			cFontFile_00895564 file;
			if (file.Open(fullPath_00895564))
			{
				uint32_t fileType = GetFileType_00895564(fullPath_00895564);
				file.GetFamilyName(&family, 1);
				uint32_t style = file.GetStyle();
				if (file.info->field_0x5c)
					kind = 2;
				added = !family.empty();
				if (added)
				{
					cFontEntry_00895564 entry;
					tFontMap_00895564::value_type value(fullPath_00895564, entry);
					value.second.family = family;
					value.second.style = style;
					value.second.kind = kind;
					value.second.fileType = fileType;
					fonts.insert(value);
					family.MakeLower();
					families.insert(family);
				}
			}
		}
	}
	return added;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
