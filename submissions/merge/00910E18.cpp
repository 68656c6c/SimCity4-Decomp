// flags: o1
// RZConvertText: converts text between the RZ string encoding (8, UTF-8),
// UTF-16 (0x10), 7-bit text (0) and a Windows code page (-1 = the system's;
// -2 means "same as RZ").
// Origin: the UTF-8 decoder and encoder follow the logic of GNU libiconv's
// lib/utf8.h (utf8_mbtowc / utf8_wctomb, LGPL), narrowed to 16-bit units; the
// text here was rewritten from the listing, no library source was opened.
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "gzcom.h"
#include <vector>

uint32_t RZConvertText(const void *src, uint32_t srcLength, int srcEncoding,
	void *dest, uint32_t *destLength, int destEncoding);   // 0x00910E18

// (the code page of the C locale, from its name; cached, -3 = not yet known)
extern int gRZSystemCodePage;   // 0x00B1688C

int RZGetSystemCodePage();   // 0x00910014
// vector<char>::resize(n) is called out of line (0x0045C590, game code), so
// under its own name
class cRZCharVectorResize
{
public:
	void ResizeChars(uint32_t size);
};

// (converts between two encodings through UTF-16; the source length is passed
// in edi)
#pragma code_seg(".text$00910B3C")
static uint32_t RZConvertThroughUTF16(const void *src, uint32_t srcLength, int srcEncoding,
	void *dest, uint32_t *destLength, int destEncoding)
{
	char stackBuffer[0x400];
	uint32_t size = srcLength * 2 + 4;
	std::vector<char> heapBuffer;
	char *buffer = stackBuffer;
	if (size > sizeof(stackBuffer))
	{
		reinterpret_cast<cRZCharVectorResize *>(&heapBuffer)->ResizeChars(size);
		buffer = heapBuffer.begin();
	}
	if (RZConvertText(src, srcLength, srcEncoding, buffer, &size, 0x10) == srcLength &&
		RZConvertText(buffer, size, 0x10, dest, destLength, destEncoding) == size)
		return srcLength;
	*destLength = 0;
	return 0;
}

static inline bool RZIs7BitText(const uint8_t *text, uint32_t length)
{
	for (uint32_t i = 0; i < length; i++)
		if (text[i] > 0x7F)
			return false;
	return true;
}

// Origin: the UTF-8 decoder and encoder follow GNU libiconv, lib/utf8.h (LGPL); written from the listing.
typedef uint16_t W;
#pragma code_seg(".text$00910E18")
uint32_t RZConvertText(const void *source, uint32_t srcLength, int srcEncoding,
	void *dest, uint32_t *destLength, int destEncoding)
{
	int utf16 = 0x10;   // a variable, not a constant: with the number or a const the second test for UTF-16 at 0091128E is dropped
	if (srcLength == 0)
	{
		*destLength = 0;
		return 0;
	}
	if (srcEncoding == -2)
		srcEncoding = 8;
	else if (srcEncoding == -1)
		srcEncoding = RZGetSystemCodePage();
	if (destEncoding == -2)
		destEncoding = 8;
	else if (destEncoding == -1)
		destEncoding = RZGetSystemCodePage();
	const uint8_t *src = (const uint8_t *)source;
	if (srcEncoding != utf16 && RZIs7BitText(src, srcLength))
		srcEncoding = 0;

	if (srcEncoding == destEncoding || (srcEncoding == 0 && destEncoding != utf16) ||
		(srcEncoding != utf16 && destEncoding == 0))
	{
		if (src != dest)
		{
			srcLength = (std::min)(srcLength, *destLength);
			if (destEncoding == utf16)
				memcpy(dest, src, srcLength * 2);
			else
				memcpy(dest, src, srcLength);
		}
		*destLength = srcLength;
		return srcLength;
	}
	if (srcEncoding == utf16 && destEncoding == 0)
	{
		uint32_t count = (std::min)(srcLength, *destLength);
		const uint16_t *s = (const uint16_t *)src;
		const uint16_t *sEnd = s + count;
		char *d = (char *)dest;
		while (s < sEnd)
		{
			*d = (char)*s++;
			d++;
		}
		*destLength = count;
		return count;
	}
	if (src == dest)
		return 0;

	if (srcEncoding == 8 && destEncoding == utf16)
	{
		const uint8_t *s = src;
		const uint8_t *sEnd = s + srcLength;
		uint16_t *d = (uint16_t *)dest;
		uint16_t *dEnd = d + *destLength;
		while (s < sEnd)
		{
			if (d >= dEnd)
				break;
			int n = sEnd - s;
			uint8_t c = *s;
			if (c < 0x80)
			{
				*d = c;
				s++;
			}
			else if (c < 0xC2)
				break;
			else if (c < 0xE0)
			{
				if (n < 2)
					break;
				if (!((s[1] ^ 0x80) < 0x40))
					break;
				*d = ((W)(c & 0x1F) << 6) | (W)(s[1] ^ 0x80);
				s += 2;
			}
			else if (c < 0xF0)
			{
				if (n < 3)
					break;
				if (!((s[1] ^ 0x80) < 0x40 && (s[2] ^ 0x80) < 0x40 && (c >= 0xE1 || s[1] >= 0xA0)))
					break;
				*d = ((W)(c & 0x0F) << 12) | ((W)(s[1] ^ 0x80) << 6) | (W)(s[2] ^ 0x80);
				s += 3;
			}
			else if (c < 0xF8)
			{
				if (n < 4)
					break;
				if (!((s[1] ^ 0x80) < 0x40 && (s[2] ^ 0x80) < 0x40 && (s[3] ^ 0x80) < 0x40 && (c >= 0xF1 || s[1] >= 0x90)))
					break;
				*d = ((W)(c & 0x07) << 18) | ((W)(s[1] ^ 0x80) << 12) | ((W)(s[2] ^ 0x80) << 6) | (W)(s[3] ^ 0x80);
				s += 4;
			}
			else if (c < 0xFC)
			{
				if (n < 5)
					break;
				if (!((s[1] ^ 0x80) < 0x40 && (s[2] ^ 0x80) < 0x40 && (s[3] ^ 0x80) < 0x40 && (s[4] ^ 0x80) < 0x40 && (c >= 0xF9 || s[1] >= 0x88)))
					break;
				*d = ((W)(c & 0x03) << 24) | ((W)(s[1] ^ 0x80) << 18) | ((W)(s[2] ^ 0x80) << 12) | ((W)(s[3] ^ 0x80) << 6) | (W)(s[4] ^ 0x80);
				s += 5;
			}
			else if (c < 0xFE)
			{
				if (n < 6)
					break;
				if (!((s[1] ^ 0x80) < 0x40 && (s[2] ^ 0x80) < 0x40 && (s[3] ^ 0x80) < 0x40 && (s[4] ^ 0x80) < 0x40 && (s[5] ^ 0x80) < 0x40 && (c >= 0xFD || s[1] >= 0x84)))
					break;
				*d = ((W)(c & 0x01) << 30) | ((W)(s[1] ^ 0x80) << 24) | ((W)(s[2] ^ 0x80) << 18) | ((W)(s[3] ^ 0x80) << 12) | ((W)(s[4] ^ 0x80) << 6) | (W)(s[5] ^ 0x80);
				s += 6;
			}
			else
				break;
			d++;
		}
		srcLength = s - src;
		*destLength = d - (uint16_t *)dest;
		return srcLength;
	}
	if (srcEncoding == utf16 && destEncoding == 8)
	{
		const uint16_t *s = (const uint16_t *)src;
		const uint16_t *sEnd = s + srcLength;
		uint8_t *d = (uint8_t *)dest;
		uint8_t *dEnd = d + *destLength;
		while (s < sEnd)
		{
			uint32_t wc = *s++;
			int count;
			if (wc < 0x80)
				count = 1;
			else if (wc < 0x800)
				count = 2;
			else if (wc < 0x10000)
				count = 3;
			else if (wc < 0x200000)
				count = 4;
			else if (wc < 0x4000000)
				count = 5;
			else if (wc <= 0x7FFFFFFF)
				count = 6;
			else
				break;
			if (d + count > dEnd)
				break;
			switch (count)
			{
			case 6: d[5] = 0x80 | (wc & 0x3F); wc = wc >> 6; wc |= 0x4000000;
			case 5: d[4] = 0x80 | (wc & 0x3F); wc = wc >> 6; wc |= 0x200000;
			case 4: d[3] = 0x80 | (wc & 0x3F); wc = wc >> 6; wc |= 0x10000;
			case 3: d[2] = 0x80 | (wc & 0x3F); wc = wc >> 6; wc |= 0x800;
			case 2: d[1] = 0x80 | (wc & 0x3F); wc = wc >> 6; wc |= 0xC0;
			case 1: d[0] = wc;
			}
			d += count;
		}
		srcLength = s - (const uint16_t *)src;
		*destLength = d - (uint8_t *)dest;
		return srcLength;
	}
	if (srcEncoding == 0 && destEncoding == utf16)
	{
		uint16_t *d = (uint16_t *)dest;
		uint32_t count = (std::min)(srcLength, *destLength);
		for (uint32_t i = 0; i < count; i++, d++)
			*d = src[i];
		*destLength = count;
		return count;
	}
	if (srcEncoding != utf16 && destEncoding == 8)
		return RZConvertThroughUTF16(src, srcLength, srcEncoding, dest, destLength, 8);
	if (srcEncoding == 8 && destEncoding != utf16)
		return RZConvertThroughUTF16(src, srcLength, 8, dest, destLength, destEncoding);
	int result;
	if (srcEncoding != utf16 && destEncoding == utf16)
		result = MultiByteToWideChar(srcEncoding, 0, (LPCSTR)src, srcLength, (LPWSTR)dest, *destLength);
	else if (srcEncoding == utf16 && destEncoding != utf16)
	{
		char defaultChar = ' ';
		BOOL usedDefault = FALSE;
		result = WideCharToMultiByte(destEncoding, 0, (LPCWSTR)src, srcLength, (LPSTR)dest, *destLength,
			&defaultChar, &usedDefault);
	}
	else
	{
		*destLength = 0;
		return 0;
	}
	if (result)
		*destLength = result;
	else
		*destLength = srcLength = 0;
	return srcLength;
}


#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// merge-into: src/o1/_unsorted/F170_convutf16.cpp
// merge-vas: 00910E18
