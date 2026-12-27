// cSC4WinAnimationRecorder_00795180::GetGXDirectory: finds the directory of the graphics tool gx.exe, in "Bin\GX\" below
// one of the parent directories of the game, and notes whether the tool is there.
// codegen-only: no vtable store for the string interfaces, both plain forms were tested in this file
#define GZ_UNKNOWN_NOVTABLE
#include <string>
// codegen-only: the game's library copies char * ranges byte by byte (see its out-of-line range
// constructor at 0x00408420) and only const char * ranges with memmove (0x00407FA0).
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}   // (game code inlines it)
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C (d16)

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

class cRZDirectory_00795180
{
public:
	static bool DoesDirectoryExist(const cRZString &path);   // 0x0091B6CA
};
bool RZFileExists_00795180(const cIGZString &path);                                          // 0x00919E96
bool RZSplitPathStrings_00795180(const cRZString *path, cRZString *parts, int *partCount);   // 0x0091958B

class cISC4App_00795180
{
public:
	virtual void vfn_0x00_00795180();
	virtual void vfn_0x04_00795180();
	virtual void vfn_0x08_00795180();
	virtual void vfn_0x0c_00795180();
	virtual void vfn_0x10_00795180();
	virtual void vfn_0x14_00795180();
	virtual void vfn_0x18_00795180();
	virtual void vfn_0x1c_00795180();
	virtual void vfn_0x20_00795180();
	virtual void vfn_0x24_00795180();
	virtual void vfn_0x28_00795180();
	virtual void vfn_0x2c_00795180();
	virtual void vfn_0x30_00795180();
	virtual void vfn_0x34_00795180();
	virtual void vfn_0x38_00795180();
	virtual void vfn_0x3c_00795180();
	virtual void vfn_0x40_00795180();
	virtual void vfn_0x44_00795180();
	virtual void vfn_0x48_00795180();
	virtual void vfn_0x4c_00795180();
	virtual void vfn_0x50_00795180();
	virtual void vfn_0x54_00795180();
	virtual void vfn_0x58_00795180();
	virtual void vfn_0x5c_00795180();
	virtual void vfn_0x60_00795180();
	virtual void vfn_0x64_00795180();
	virtual void vfn_0x68_00795180();
	virtual void vfn_0x6c_00795180();
	virtual void vfn_0x70_00795180();
	virtual void vfn_0x74_00795180();
	virtual void vfn_0x78_00795180();
	virtual void vfn_0x7c_00795180();
	virtual void vfn_0x80_00795180();
	virtual void vfn_0x84_00795180();
	virtual void vfn_0x88_00795180();
	virtual void vfn_0x8c_00795180();
	virtual void vfn_0x90_00795180();
	virtual void vfn_0x94_00795180();
	virtual void vfn_0x98_00795180();
	virtual void vfn_0x9c_00795180();
	virtual void vfn_0xa0_00795180();
	virtual void vfn_0xa4_00795180();
	virtual void vfn_0xa8_00795180();
	virtual void vfn_0xac_00795180();
	virtual void vfn_0xb0_00795180();
	virtual void vfn_0xb4_00795180();
	virtual void vfn_0xb8_00795180();
	virtual void vfn_0xbc_00795180();
	virtual void vfn_0xc0_00795180();
	virtual void vfn_0xc4_00795180();
	virtual void vfn_0xc8_00795180();
	virtual void GetAppDirectory(cRZString &path);   // 0xcc
};
extern cISC4App_00795180 *gSC4App_00795180;   // 0x00B43C94

class cSC4WinAnimationRecorder_00795180
{
public:
	bool GetGXDirectory();

	uint8_t pad_0x000[0x1a4];
	bool mFoundGX;            // +0x1a4
	cRZString mGXDirectory;   // +0x1a8
};

#pragma code_seg(".text$00795180")
bool cSC4WinAnimationRecorder_00795180::GetGXDirectory()
{
	if (mGXDirectory.empty() || !cRZDirectory_00795180::DoesDirectoryExist(mGXDirectory))
	{
		mGXDirectory = "<unknown>";
		cRZString directory;
		if (gSC4App_00795180)
		{
			gSC4App_00795180->GetAppDirectory(directory);
			cRZString parts[2];
			int partCount = 2;
			while (RZSplitPathStrings_00795180(&directory, parts, &partCount) && partCount == 2)
			{
				cRZString candidate_00795180(parts[1] + "Bin" + '\\' + "GX" + '\\');
				if (cRZDirectory_00795180::DoesDirectoryExist(candidate_00795180))
				{
					mGXDirectory = candidate_00795180;
					break;
				}
				directory = parts[1];
			}
		}
	}
	cRZString program(mGXDirectory + "gx.exe");
	mFoundGX = RZFileExists_00795180(program);
	return mFoundGX;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
