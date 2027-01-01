// The line reader of the network command generator.
// cRZString as in models/RZString.h, with the members outside the interface that this file and its neighbours call

#include <string>
#include "gzcom.h"

// (game-code lineage: the interface's base has no vtable store either)
class __declspec(novtable) cIGZUnknownNV { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
class __declspec(novtable) cIGZString : public cIGZUnknownNV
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
	cRZString() : refCount(0) {}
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
	void Trim();   // 0x0090E8A6
	cRZString *Assign(const cRZString &src);   // 0x00424380 (out-of-line operator=)
	cRZString Mid(uint32_t position, uint32_t count) const;   // 0x0090EA57
	bool BeginsWith(const char *prefix, uint32_t length);   // 0x0090E443
	cRZString SplitToken(const char *delimiters);   // 0x0090E98C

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

extern "C" int __cdecl atoi(const char *s);
class cIGZIStream_0081EF00_0081ED50
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60_0081ED50();
	virtual void vfn_0x64_0081ED50(); virtual void vfn_0x68_0081ED50(); virtual void vfn_0x6c_0081ED50(); virtual void vfn_0x70_0081ED50(); virtual void vfn_0x74_0081ED50();
	virtual void vfn_0x78_0081ED50(); virtual void vfn_0x7c_0081ED50(); virtual void vfn_0x80_0081ED50(); virtual void vfn_0x84_0081ED50(); virtual void vfn_0x88_0081ED50();
	virtual void vfn_0x8c_0081ED50(); virtual void vfn_0x90_0081ED50(); virtual void vfn_0x94_0081ED50(); virtual void vfn_0x98_0081ED50(); virtual void vfn_0x9c_0081ED50();
	virtual void vfn_0xa0_0081ED50(); virtual void vfn_0xa4_0081ED50(); virtual void vfn_0xa8_0081ED50(); virtual void vfn_0xac_0081ED50(); virtual void vfn_0xb0_0081ED50();
	virtual void vfn_0xb4_0081ED50(); virtual void vfn_0xb8_0081ED50(); virtual void vfn_0xbc_0081ED50(); virtual void vfn_0xc0_0081ED50(); virtual void vfn_0xc4_0081ED50();
	virtual void vfn_0xc8_0081ED50(); virtual void vfn_0xcc_0081ED50(); virtual void vfn_0xd0_0081ED50(); virtual void vfn_0xd4_0081ED50(); virtual void vfn_0xd8_0081ED50();
	virtual void vfn_0xdc_0081ED50(); virtual void vfn_0xe0_0081ED50(); virtual void vfn_0xe4_0081ED50(); virtual void vfn_0xe8_0081ED50(); virtual void vfn_0xec_0081ED50();
	virtual void vfn_0xf0_0081ED50(); virtual void vfn_0xf4_0081ED50(); virtual void vfn_0xf8_0081ED50(); virtual void vfn_0xfc_0081ED50(); virtual void vfn_0x100_0081ED50();
	virtual bool Read(void *data, uint32_t &length);   // +0x104
};
class cRZNetCommandGenerator_0081EF00_0081ED50 {
public:
    bool ReadLine_0081EF00(cIGZIStream_0081EF00_0081ED50 *in, cRZString &line, cRZString &buffer, uint32_t maxLength);   // 0x0081ED50
    void DecodeCommand_0081EF00_0081ED50(cRZString &line, cRZString *command);                                  // 0x0081EBD0
    bool ReadCommandInput_0081ED50(cIGZIStream_0081EF00_0081ED50 *in, cRZString *command, int *kind);
};
#pragma code_seg(".text$0081ED50")
// Takes the next line, without its line end, out of the buffer; reads more of the stream when the buffer holds none.
bool cRZNetCommandGenerator_0081EF00_0081ED50::ReadLine_0081EF00(cIGZIStream_0081EF00_0081ED50 *in, cRZString &line, cRZString &buffer, uint32_t maxLength)
{
	char data[0x200];
	line.clear();
	bool result = false;
	for (;;)
	{
		uint32_t length = sizeof(data);
		uint32_t end = buffer.find("\n");
		if (end != std::string::npos)
		{
			if (buffer.size() >= 2 && buffer[end - 1] == '\r')
				line.assign(buffer, 0, end - 1);
			else
				line.assign(buffer, 0, end);
			buffer.erase(0, end + 1);
			result = true;
			break;
		}
		if (buffer.size() >= maxLength)
		{
			line.assign(buffer, 0, maxLength);
			result = true;
			break;
		}
		if (in->Read(data, length))
		{
			buffer.Append(data, length);
			end = buffer.find("\n");
			if (end != std::string::npos)
			{
				if (buffer.size() >= 2 && buffer[end - 1] == '\r')
					line.assign(buffer, 0, end - 1);
				else
					line.assign(buffer, 0, end);
				buffer.erase(0, end + 1);
				result = true;
				break;
			}
		}
		else
		{
			if (!buffer.empty())
			{
				line.Assign(buffer);
				result = true;
			}
			break;
		}
	}
	return result;
}
#pragma code_seg()
