// flags: o1
// The framework's text-encoding helpers: character classification and the
// conversions between the RZ string encoding (8, UTF-8), UTF-16 (0x10) and
// the system code page (-1; -2 means "same as RZ"). The conversion itself is
// 0x00910E18 and is only declared here. Names are not known.
#include <stdlib.h>
#include <stdarg.h>
#include <process.h>
#include <string.h>
#include <locale.h>
#include <windows.h>
#include "gzcom.h"
#include <string>
#include <hash_map>
#include <hash_set>
#include "cIGZString.h"

uint32_t RZConvertText(const void *src, uint32_t srcLength, int srcEncoding,
	void *dest, uint32_t *destLength, int destEncoding);   // 0x00910E18

uint32_t GetPreviousCharLength(const char *text, uint32_t length, int encoding);   // 0x0091073C
bool UTF16IsThaiDecorationChar(uint32_t c);   // 0x00911B3E
// (the length in bytes of the character that ends at text, with Thai clusters)
#pragma code_seg(".text$00912632")
uint32_t GetPreviousComposedCharLength(const char *text, uint32_t length, int encoding)
{
	if (length)
	{
		if (encoding == 8)
		{
			const char *p = text;
			if ((uint8_t)p[-1] <= 0x7F)
				return 1;
			do
			{
				uint32_t n = GetPreviousCharLength(p, length, 8);
				uint16_t wc;
				uint32_t outLength = 1;
				p -= n;
				RZConvertText(p, n, 8, &wc, &outLength, 0x10);
				if (!UTF16IsThaiDecorationChar(wc))
					break;
				length -= n;
			} while (length);
			return text - p;
		}
		else if (encoding == 0x10)
		{
			const uint16_t *end = (const uint16_t *)text;
			const uint16_t *p = end;
			if (end[-1] <= 0x7F)
				return 1;
			do
			{
				p--;
				if (!UTF16IsThaiDecorationChar(*p))
					break;
			} while (--length);
			return end - p;
		}
		return GetPreviousCharLength(text, length, encoding);
	}
	return 0;
}

#pragma code_seg()
