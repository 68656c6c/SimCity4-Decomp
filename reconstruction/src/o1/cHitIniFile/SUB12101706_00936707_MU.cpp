// flags: o1
// Near misses of dec/w10_config.cpp (this file repeats that file, then adds four functions that differ).
#include <string.h>
#include <stdio.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cIGZString.h"

// (cRZString as it will be in cRZString.h)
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
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	void LTrim_00936707();    // 0x0090E869 (the names of these four are from the Mac build)
	void RTrim_00936707();    // 0x0090E887
	void Trim_00936707();     // 0x0090E8A6
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C
	const char *ToCharCall() const;   // 0x009D7E63 (ToChar's code, called directly)
	uint32_t StrlenCall() const;      // 0x0090E4B6 (Strlen's code, called directly)
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString &AppendText_00936707(const char *text);   // 0x0090EA42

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

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t access, uint32_t creation, uint32_t sharing) = 0;
	virtual bool IsOpen() = 0;
	virtual bool Close() = 0;
	virtual uint32_t Position_00936707() = 0;   // (names of 06..27 inferred from use)
	virtual uint32_t Length_00936707() = 0;
	virtual void Unused08() = 0;   virtual void Unused09() = 0;
	virtual void Unused10() = 0;   virtual bool SeekToRelativePosition_00936707(int offset) = 0;
	virtual uint32_t SeekToPosition_00936707(uint32_t position) = 0;   virtual void Unused13() = 0;
	virtual bool Read(void *buffer, uint32_t size) = 0;   virtual void Unused15() = 0;
	virtual bool Write(const void *buffer, uint32_t size) = 0;   virtual void Unused17() = 0;
	virtual void Unused18() = 0;   virtual void Unused19() = 0;
	virtual void Unused20() = 0;   virtual bool Exists_00936707() = 0;
	virtual void Unused22() = 0;   virtual void Unused23() = 0;
	virtual void Unused24() = 0;   virtual void Unused25() = 0;
	virtual void Unused26() = 0;   virtual void Unused27() = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual void GetOpenModes(uint32_t *access, uint32_t *creation, uint32_t *sharing) = 0;
};

// +0x1C: the sections (12 bytes)
class cRZIniFileSections_00936707
{
public:
	cRZIniFileSections_00936707();    // 0x00671890
	~cRZIniFileSections_00936707();   // 0x00662B30
	void clear();            // 0x00662AF0
	void *find(const cRZString &name);   // 0x00662840 (the node, or the header)
	void *header;
	void *data[2];   // (leftmost node is the header's +8)
};

// +0x28: the entries, (key, value) string pairs (12 bytes)
class cRZIniFileEntries_00936707
{
public:
	cRZIniFileEntries_00936707();    // 0x0081D200
	~cRZIniFileEntries_00936707();   // 0x0081D1B0
	void *find(const cRZString &name);   // 0x00662840 (same code as the sections' find)
	void *header;
	void *data[2];
};

class cRZIniFile_00936707
{
public:
	cRZIniFile_00936707();
	cRZIniFile_00936707(const cRZString &path);
	cRZIniFile_00936707(cIGZFile *file);
	virtual ~cRZIniFile_00936707();

	virtual const cIGZString &GetPath() const;      // (0x0091C570, shared with cRZFile)
	virtual void SetPath(const cRZString &path);
	void SetPathCall_00936707(const cRZString &path);   // (the same code, called directly)
	virtual cIGZFile *GetFile_00936707() const;              // (0x009DB800, shared)
	virtual bool SetFile_00936707(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry_00936707(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber_00936707(const cRZString &section, const cRZString &key, int *value);
	virtual uint32_t ReadBinaryEntry_00936707(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry_00936707(const cRZString &section, const cRZString &key, void *data, uint32_t size);
	virtual bool WriteEntry_00936707(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber_00936707(const cRZString &section, const cRZString &key, int value);
	virtual bool WriteBinaryEntry_00936707(const cRZString &section, const cRZString &key, const void *data, uint32_t size);
	virtual bool EnumEntries_00936707(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool EnumSections_00936707(void (*callback)(cRZString *, cRZString *, void *), void *context);   // (name from the Mac build)
	virtual bool SectionExists_00936707(const cIGZString &section);
	virtual bool SetLeaveFileOpenBetweenOperations_00936707(bool value);
	virtual bool LoadSectionNames(bool create);   // 0x0091DB73
	virtual bool GetFileLine_00936707(cRZString &line);
	virtual bool Open(bool forWriting);

protected:
	cRZString path;                 // +0x04
	bool flag18;                    // +0x18
	bool dirty;                     // +0x19
	cRZIniFileSections_00936707 sections;    // +0x1C
	cRZIniFileEntries_00936707 entries;      // +0x28
	cIGZFile *file;                 // +0x34
	bool flag38;                    // +0x38
};

template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGame
{
public:
	cRZSysServPtrGame();
	~cRZSysServPtrGame();
	operator T*() const { return srv; }
	T *operator->() const { return srv; }
protected:
	T *srv;
};

unsigned long RZStringToULong_00936707(const char *text);   // 0x0090FE93

class cIGZServiceBB1BD9A8_00936707 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual bool Slot9_00936707(const cIGZString &path) = 0;   // +0x24
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual void Unused26() = 0;
	virtual void Unused27() = 0;
	virtual void Unused28() = 0;
	virtual void Unused29() = 0;
	virtual void Unused30() = 0;
	virtual void Unused31() = 0;
	virtual void Unused32() = 0;
	virtual void Unused33() = 0;
	virtual void Unused34() = 0;
	virtual void Unused35() = 0;
	virtual void Unused36() = 0;
	virtual void Unused37() = 0;
	virtual void Unused38() = 0;
	virtual void Unused39() = 0;
	virtual void Unused40() = 0;
	virtual void Unused41() = 0;
	virtual void Unused42() = 0;
	virtual void Slot43_00936707(uint32_t id, void *object) = 0;   // +0xAC
	virtual bool Slot44(uint32_t id, uint32_t iid, void **outPtr) = 0;   // +0xB0
	virtual void Unused45() = 0;
	virtual void Slot46(uint32_t id, uint32_t value) = 0;   // +0xB8
};

typedef cRZSysServPtrGame<cIGZServiceBB1BD9A8_00936707, 0xBB1BD9A8, 0x1B2CE671> cSoundLogServicePtr_00936707;

#include <set>
#include <map>
#include "cRZAutoRefCount.h"

// ---- the sound system's configuration object (inferred name cSndConfig_00936707; created
// by the director 0x9B2D3D2F as class 3D802D67 through 0x00936480) ----
// A settings file (cRZIniFile_00936707) plus a second interface at +0x3C (vtable 0x00AD2394,
// reference counted at +0x40) that reads the "Config" section and then the
// "DBSegments" / "ResourceFactories" sections.

class cIGZSoundConfig_00936707 : public cIGZUnknown
{
public:
	virtual bool Load() = 0;       // 0x0093756A
	virtual bool Slot4_00936707() = 0;      // 0x00937159
	virtual bool EnumEntries_00936707(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context) = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual bool ReadEntry_00936707(const cRZString &section, const cRZString &key, cRZString &value) = 0;
};

class cSndConfig_00936707 : public cRZIniFile_00936707, public cIGZSoundConfig_00936707
{
public:
	cSndConfig_00936707();
	cSndConfig_00936707(cIGZFile *file);
	virtual ~cSndConfig_00936707();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Load();
	virtual bool Slot4_00936707();
	virtual bool EnumEntries_00936707(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);
	virtual bool SetPath(const cIGZString &path);
	virtual bool ReadEntry_00936707(const cRZString &section, const cRZString &key, cRZString &value);
	using cRZIniFile_00936707::SetPath;

	bool AddDataBlock_00936707(const cIGZString &path);
	bool LoadTrackDataBlocks_00936707();
	bool LoadHitManTypeGroups_00936707();
	bool LoadSndDataSourceCreators_00936707();
	bool LoadSndCreators_00936707();
	bool LoadResourceFactories_00936707();
	bool LoadPackedDbSegments_00936707();
	bool AddGroupEntry(uint32_t id, cRZString &text);
	bool AddPackedDbSegment_00936707(uint32_t key, const cRZString &text);
	bool RegisterFactory_00936707(uint32_t key, const cIGZString &clsidText);

private:
	uint32_t refCount;          // +0x40
	std::set<uint32_t> ids;     // +0x44
	bool flag50;                // +0x50
	cRZString name;             // +0x54
};










// (the game's copy of this template function, 0x00408AE0, is used, not a new one)
namespace std {
template <> string operator+<char, char_traits<char>, allocator<char> >(const string &, const string &);
}

class cISndTarget_00936707
{
public:
	virtual void Unused00();
	virtual void Unused01_00936707();
	virtual void Unused02_00936707();
	virtual void Slot3(uint32_t value, cRZString &text) = 0;
};

class cISndGroup_00936707 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual cISndTarget_00936707 *Slot12() = 0;
};

#pragma code_seg(".text$00936707")
bool cSndConfig_00936707::AddGroupEntry(uint32_t id, cRZString &text)
{
	cSoundLogServicePtr_00936707 service;
	if (service)
	{
	cRZAutoRefCount<cISndGroup_00936707> group;
	if (!service->Slot44(id, 0x856C8CF7, group.AsPPVoid()))
		return false;
	cISndTarget_00936707 *target = group->Slot12();
	if (!target)
		return false;
	cRZString first(text.SplitToken(","), 0, (uint32_t)-1);
	while (first.StrlenCall())
	{
		cRZString item(first.SplitToken(":"), 0, (uint32_t)-1);
		uint32_t value = RZStringToULong_00936707(item.ToCharCall());
		target->Slot3(value, first);
		first = text.SplitToken(",");
		service->Slot46(value, id);
	}
	cRZString last(text.SplitToken(":"), 0, (uint32_t)-1);
	uint32_t value = RZStringToULong_00936707(last.ToCharCall());
	target->Slot3(value, text);
	service->Slot46(value, id);
	return true;
	}
	return false;
}





#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
// submitted: e7-a; model claude-fable-5-2
