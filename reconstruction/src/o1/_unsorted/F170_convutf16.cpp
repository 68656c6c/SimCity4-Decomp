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
#include <vector>
#include "cIGZString.h"

uint32_t RZConvertText(const void *src, uint32_t srcLength, int srcEncoding,
	void *dest, uint32_t *destLength, int destEncoding);   // 0x00910E18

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
#pragma code_seg()

// Anchor: keeps the register-convention static referenced (its real caller RZConvertText is a near miss).
template<int N> struct cF170ConvAnchor
{
	static __declspec(noinline) uint32_t Run(const void *src, uint32_t srcLength, int srcEncoding,
		void *dest, uint32_t *destLength, int destEncoding)
	{
		return RZConvertThroughUTF16(src, srcLength, srcEncoding, dest, destLength, destEncoding);
	}
};
template struct cF170ConvAnchor<0>;
