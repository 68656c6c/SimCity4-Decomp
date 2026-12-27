// flags: o1
// cHitDebugInfo_0093A588::LoadDebugInfo (vtable 0x00AD2B04 slot 9): reads the debug
// side file next to a script ("<dir><name>.<ext>" from the path), reporting
// each "SOURCEFILE <name>" line as a source file in the script's directory
// and each "{line,offset}" line as a source line.
#include <stdio.h>
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"

class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	// visible body (not byte-verified here, out-of-line copy at 0x00408B90): the file
	// name's destructor has no vtable store, so its constructor was known not to keep it
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

class cRZPathParts_0093A588
{
public:
	cRZPathParts_0093A588(const cRZString &path);
	~cRZPathParts_0093A588();   // 0x0043AF80

	const cRZString &GetNameRaw();
	bool Parse_0093A588(const cRZString &path);
	const cRZString &GetName_0093A588();
	const cRZString &GetExtension_0093A588();
	const cRZString &GetDirectory_0093A588();
	const cRZString &GetDrive_0093A588();
	bool SetName_0093A588(const cRZString &name, bool split);
	bool SetExtension_0093A588(const cRZString &extension, bool split);
	void Build(uint8_t parts);
	cRZString GetFullPath_0093A588();
	cRZString GetDriveAndDirectory();
	cRZString GetNameAndExtension_0093A588();

protected:
	// (they do not use the object)
	void EnsureLeadingDot_0093A588(cRZString *text);
	void EnsureSeparators_0093A588(cRZString *text);
	void EnsureDrive_0093A588(cRZString *text);
	const cRZString &NameInline_0093A588() { return name; }   // (GetNameRaw, expanded)

	cRZString drive;       // +0x00
	cRZString directory;   // +0x14
	cRZString name;        // +0x28
	cRZString extension;   // +0x3c
	cRZString full;        // +0x50
};

extern const char kDebugInfoExt_0093A588[];      // 0x00AD2B6C
extern const char kDebugInfoMode_0093A588[];     // 0x00AD2B40
extern const char kSourceFileFormat_0093A588[];  // 0x00AD2B4C
extern const char kSourceLineFormat_0093A588[];  // 0x00AD2B44

class cHitDebugInfo_0093A588
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Shutdown();
	virtual bool AddSourceFile_0093A588(cIGZString &file, unsigned char *data, long size);
	virtual void GetDataAddressFromFilenameAndLineNum_0093A588();
	virtual void GetFilenameAndLineNumFromDataAddress_0093A588();
	virtual void GetDataAddressFromEntryPoint_0093A588();
	virtual void GetHitFilenameFromEntryPoint_0093A588();
	virtual bool LoadDebugInfo(cIGZString &path, unsigned char *data, long size);
	virtual void LoadSymbolFile_0093A588();
	virtual bool AddSourceLine_0093A588(long line, long offset);
};

#pragma code_seg(".text$0093A588")
bool cHitDebugInfo_0093A588::LoadDebugInfo(cIGZString &path, unsigned char *data, long size)
{
	cRZPathParts_0093A588 parts(path);
	cRZString fileName_0093A588(parts.GetDriveAndDirectory() + parts.GetNameRaw() + cRZString(kDebugInfoExt_0093A588));
	FILE *file = fopen(fileName_0093A588.c_str(), kDebugInfoMode_0093A588);
	if (!file)
		return false;
	char line[0x400];
	char name[0x400];
	while (fgets(line, 0x400, file))
	{
		if (line[0] == 'S')
		{
			sscanf(line, kSourceFileFormat_0093A588, name);
			cRZString source(name);
			source = parts.GetDriveAndDirectory() + source;
			AddSourceFile_0093A588(source, data, size);
		}
		else if (line[0] == '{')
		{
			long number, offset;
			sscanf(line, kSourceLineFormat_0093A588, &number, &offset);
			AddSourceLine_0093A588(number, offset);
		}
	}
	fclose(file);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
