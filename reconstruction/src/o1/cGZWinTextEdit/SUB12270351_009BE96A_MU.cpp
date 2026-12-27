// flags: o1
// cGZWinTextEdit_009BE96A::FindText: searches the text forwards or backwards; -1 when nothing is found.
#include <stddef.h>
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cIGZString.h"
// codegen-only: a copy of cRZString.h with the constructor from a character range inline as well (its COMDAT
// copy is at 0x0044ABE0); with it and the two callees below cl sees that the string's address does not
// escape and drops the destructor's vtable store. Each callee body tested alone: without it the store stays.
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);   // 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length) : std::string(src, length), refCount(0) {}   // out-of-line COMDAT copy at 0x0044ABE0
	cRZString(const cIGZString &src);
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

template <int N> struct Idx_009BE96A {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009BE96A<N>) = 0; };
template <> struct Fill<1> { virtual void f(Idx_009BE96A<1>) = 0; };
template <class B, int N> struct IdxOn_009BE96A {};
template <class B, int N> struct FillOn_009BE96A : FillOn_009BE96A<B, N - 1> { virtual void f(IdxOn_009BE96A<B, N>) = 0; };
template <class B> struct FillOn_009BE96A<B, 0> : B {};

class cIGZWin;

// (the window base as far as the text edit uses it: 0xD8 bytes)
struct cGZWinSlot67_009BE96A : Fill<67> { virtual bool vfn_0x10C_win_009BE96A(bool flag) = 0; };   // slot 67 (its result allows the layout update)
struct cGZWinSlot92_009BE96A : FillOn_009BE96A<cGZWinSlot67_009BE96A, 24> { virtual void InvalidateSelf() = 0; };                    // slot 92
struct cGZWinSlot144_009BE96A : FillOn_009BE96A<cGZWinSlot92_009BE96A, 51>
{
	virtual bool SendMsg(cIGZWin *target, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3) = 0;   // slot 144
};
struct cGZWin : FillOn_009BE96A<cGZWinSlot144_009BE96A, 7>
{
	uint8_t pad_0x04[0x4C - 0x04];
	cIGZWin *parent;                 // +0x4C
	uint8_t pad_0x50[0xD8 - 0x50];
};

class cIGZWinTextEditSlot51_009BE96A : public Fill<51>
{
public:
	virtual uint32_t InsertText_009BE96A(const char *source, uint32_t length, uint32_t position) = 0;   // slot 51
};
class cIGZWinTextEditSlot56_009BE96A : public FillOn_009BE96A<cIGZWinTextEditSlot51_009BE96A, 4>
{
public:
	virtual uint32_t FindText(const char *needle, uint32_t length, uint32_t position, bool forward) = 0;   // slot 56
};
class cIGZWinTextEdit_009BE96A : public FillOn_009BE96A<cIGZWinTextEditSlot56_009BE96A, 4>
{
public:
	virtual void GetLineAndColumnFromIndex_009BE96A(uint32_t &line, uint32_t &column, uint32_t index) = 0;   // slot 61
	virtual void vfn_0xF8_009BE96A() = 0;
	virtual void vfn_0xFC_009BE96A() = 0;
	virtual void vfn_0x100_009BE96A() = 0;
	virtual void vfn_0x104_009BE96A() = 0;
	virtual void vfn_0x108_009BE96A() = 0;
	virtual void vfn_0x10C_009BE96A() = 0;
	virtual void vfn_0x110_009BE96A() = 0;
	virtual void vfn_0x114_009BE96A() = 0;
	virtual void IncrementInsertionPosition_009BE96A(int32_t characterCount) = 0;   // slot 70 (name inferred)
};

class cGZWinTextEdit_009BE96A : public cGZWin, public cIGZWinTextEdit_009BE96A
{
public:
	virtual void vfn_0x260_009BE96A() = 0;    // slot 152
	virtual void vfn_0x264_009BE96A() = 0;
	virtual void vfn_0x268_009BE96A() = 0;
	virtual bool vfn_0x26C_009BE96A(uint32_t reason) = 0;   // slot 155: 0 characters dropped, 1 text too long

	virtual uint32_t InsertText_009BE96A(const char *source, uint32_t length, uint32_t position);   // 0x009BF5B7

	uint32_t RemoveUnsupportedCharacters_009BE96A(cRZString &str);                                             // 0x009BF578
	uint32_t FixBadCharacterComposition_009BE96A(cRZString &str, const cRZString &before, uint32_t position);   // 0x009BE614
	void RebuildLines_009BE96A(uint32_t startLine);   // 0x009BF3E0
	uint32_t StripNewlines_009BE96A(char *str, uint32_t *length);   // 0x009BF335
	void EnsureFirstLine_009BE96A();                    // 0x009BE9ED
	void UpdateScrollbars_009BE96A(bool full);        // 0x009BDCD1
	void RefreshView_009BE96A();                      // 0x009BE945
	virtual uint32_t FindText(const char *needle, uint32_t length, uint32_t position, bool forward);   // 0x009BE96A

protected:
	cRZString text;                  // +0xDC
	uint8_t pad_0xF0[0x108 - 0xF0];
	std::vector<uint32_t> lines;     // +0x108
	uint32_t selLine;                // +0x114
	uint32_t selColumn;              // +0x118
	uint32_t selIndex;               // +0x11C
	uint32_t anchorLine;             // +0x120
	uint32_t anchorColumn;           // +0x124
	uint32_t editFlags;              // +0x128
	int32_t characterSet;            // +0x12C
	uint8_t pad_0x130[0x1D0 - 0x130];
	uint32_t maxLength;              // +0x1D0
};

uint32_t __cdecl RZCharCount_009BE96A(const char *p, uint32_t length, int32_t characterSet);   // 0x009107D8
uint32_t __cdecl RZNextCharLength_009BE96A(const char *p, uint32_t remaining, int32_t characterSet);   // 0x009106A9
uint16_t __cdecl RZDecodeChar_009BE96A(const char *p, uint32_t *length, int32_t characterSet);           // 0x009115F0
uint16_t __cdecl RZDecodePreviousChar_009BE96A(const char *p, uint32_t *length, int32_t characterSet);   // 0x0091163F
int __cdecl RZThaiBreakType_009BE96A(uint32_t c1, uint32_t c2, uint32_t c3);                             // 0x00911A40

#pragma code_seg(".text$009BE96A")
uint32_t cGZWinTextEdit_009BE96A::FindText(const char *needle, uint32_t length, uint32_t position, bool forward)
{
	if (forward)
	{
		uint32_t found = text.find(needle, position, length);
		return found < text.size() ? found : (uint32_t)-1;
	}
	uint32_t found = text.rfind(needle, position, length);
	return found < text.size() ? found : (uint32_t)-1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
