#include <string>
#include "gzcom.h"

class cIGZString : public cIGZUnknown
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
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }   // 0x00424380
	virtual ~cRZString() {}   // 0x00414250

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

// A localized string: a cRZString plus its resource key.
class cSLString_004CF8A0 : public cRZString
{
public:
	cSLString_004CF8A0(uint32_t group, uint32_t instance, bool load);   // 0x00603580
	uint32_t key[3];
};

class cISC4NetworkOccupant_004CF8A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004CF8A0() = 0; virtual void vfn_0x10_004CF8A0() = 0; virtual void vfn_0x14_004CF8A0() = 0; virtual void vfn_0x18_004CF8A0() = 0;
	virtual void vfn_0x1c_004CF8A0() = 0; virtual void vfn_0x20_004CF8A0() = 0; virtual void vfn_0x24_004CF8A0() = 0; virtual void vfn_0x28_004CF8A0() = 0;
	virtual void vfn_0x2c_004CF8A0() = 0; virtual void vfn_0x30_004CF8A0() = 0; virtual void vfn_0x34_004CF8A0() = 0; virtual void vfn_0x38_004CF8A0() = 0;
	virtual void vfn_0x3c_004CF8A0() = 0; virtual void vfn_0x40_004CF8A0() = 0; virtual void vfn_0x44_004CF8A0() = 0; virtual void vfn_0x48_004CF8A0() = 0;
	virtual void vfn_0x4c_004CF8A0() = 0; virtual void vfn_0x50_004CF8A0() = 0; virtual void vfn_0x54_004CF8A0() = 0;
	virtual bool IsOfType(int networkType) const = 0;   // +0x58
};
class cISC4Occupant_004CF8A0 : public cIGZUnknown {};

class cISC4PlumbingSimulator_004CF8A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004CF8A0() = 0; virtual void vfn_0x10_004CF8A0() = 0; virtual void vfn_0x14_004CF8A0() = 0; virtual void vfn_0x18_004CF8A0() = 0;
	virtual void vfn_0x1c_004CF8A0() = 0; virtual void vfn_0x20_004CF8A0() = 0; virtual void vfn_0x24_004CF8A0() = 0; virtual void vfn_0x28_004CF8A0() = 0;
	virtual void vfn_0x2c_004CF8A0() = 0; virtual void vfn_0x30_004CF8A0() = 0; virtual void vfn_0x34_004CF8A0() = 0; virtual void vfn_0x38_004CF8A0() = 0;
	virtual void vfn_0x3c_004CF8A0() = 0; virtual void vfn_0x40_004CF8A0() = 0; virtual void vfn_0x44_004CF8A0() = 0;
	virtual int GetNumPipes() = 0;             // +0x48
	virtual int GetNumDistressedPipes() = 0;   // +0x4c
};
extern cISC4PlumbingSimulator_004CF8A0 *gPlumbingSimulator_004CF8A0;   // 0x00B43D94

class cSC4ViewInputControlQuery_004CF8A0
{
public:
	char pad_0x00[0x2c];
	cISC4Occupant_004CF8A0 *hoveredOccupant;   // +0x2c
	bool IsDebugQueryEnabled_004CF8A0();       // 0x004C4700
	void GetNetworkOccupantSummaryInfo(cRZString &title, cRZString &text);
};

// Names the network piece under the cursor (roads, rails, pipes, ...).
#pragma code_seg(".text$004CF8A0")
void cSC4ViewInputControlQuery_004CF8A0::GetNetworkOccupantSummaryInfo(cRZString &title, cRZString &text)
{
	cISC4NetworkOccupant_004CF8A0 *occupant;
	if (hoveredOccupant->QueryInterface(0xa821ef94, (void **)&occupant))
	{
		if (occupant->IsOfType(2))
			title = cSLString_004CF8A0(0xea5524eb, 0xaa5589fb, true);
		else if (occupant->IsOfType(8))
			title = cSLString_004CF8A0(0xea5524eb, 0x8b8c5cbd, true);
		else if (occupant->IsOfType(12))
			title = cSLString_004CF8A0(0xea5524eb, 0x2be09c9e, true);
		else if (occupant->IsOfType(0))
			title = cSLString_004CF8A0(0xea5524eb, 0x6a5589d4, true);
		else if (occupant->IsOfType(1))
			title = cSLString_004CF8A0(0xea5524eb, 0x4a5589f3, true);
		else if (occupant->IsOfType(10))
			title = cSLString_004CF8A0(0xea5524eb, 0x4bd9fdd8, true);
		else if (occupant->IsOfType(11))
			title = cSLString_004CF8A0(0xea5524eb, 0xcbe09c9b, true);
		else if (occupant->IsOfType(9))
			title = cSLString_004CF8A0(0xea5524eb, 0x0be09ca2, true);
		else if (occupant->IsOfType(3))
			title = cSLString_004CF8A0(0xea5524eb, 0x8a558a04, true);
		else if (occupant->IsOfType(4))
		{
			title = cSLString_004CF8A0(0xea5524eb, 0x0a558a0a, true);
			if (IsDebugQueryEnabled_004CF8A0())
			{
				// The binary loads the simulator into ecx for the first call and copies it to esi for the second
				// (0x004CFA90 to 0x004CFAAA). The matched 0x00423140 and 0x00567DF0 have the same copy
				// and the same text: one call through the global, one through a local that was set from it.
				// (An inline accessor of the global at both calls gives the same bytes here, but not in 0x00567DF0.)
				cISC4PlumbingSimulator_004CF8A0 *simulator = gPlumbingSimulator_004CF8A0;
				text.Sprintf("Distressed Pipes: %d / %d\n", simulator->GetNumDistressedPipes(), gPlumbingSimulator_004CF8A0->GetNumPipes());
			}
		}
		else if (occupant->IsOfType(7))
			title = cSLString_004CF8A0(0xea5524eb, 0x8a558a10, true);
		else if (occupant->IsOfType(6))
			title = cSLString_004CF8A0(0xea5524eb, 0x8b8c5cd0, true);
		occupant->Release();
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
