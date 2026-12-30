// flags: o1
// Checksums over text (CRC-24) and bytes (CRC-32, most significant bit first).
// Origin: Scion (https://github.com/nsgomez/scion, LGPL-2.1-or-later), framework/src/nRZHash.cpp and
// cRZHashStringCRCInitializer.cpp; names and structure from there, the two loops as in the binary.
// The tables are built on first use.
#include <ctype.h>

typedef unsigned int uint32_t;

namespace nRZHash
{
	extern bool gbInitialized;           // 0x00B63300
	extern uint32_t gCRC24Table[256];    // 0x00B62F00
	extern uint32_t gCRC32Table[256];    // 0x00B62B00
}

class cRZHashStringCRCInitializer
{
public:
	cRZHashStringCRCInitializer();
};

// 0x00932F06, supplied by the Scion object in the build. Its body must be visible here: only then does the
// temporary share the stack slot of a parameter.
#pragma code_seg(".text$00932F06")
inline cRZHashStringCRCInitializer::cRZHashStringCRCInitializer()
{
	if (nRZHash::gbInitialized)
		return;

	nRZHash::gbInitialized = true;

	for (int i = 0; i < 256; i++)
	{
		uint32_t crc = i << 16;
		for (int bit = 8; bit != 0; bit--)
		{
			crc <<= 1;
			if (crc & 0x1000000)
				crc ^= 0x1864CFB;
		}
		nRZHash::gCRC24Table[i] = crc;
	}

	for (int i = 0; i < 256; i++)
	{
		uint32_t crc = i << 24;
		for (int bit = 8; bit != 0; bit--)
		{
			if (crc & 0x80000000)
				crc = (crc << 1) ^ 0x4C11DB7;
			else
				crc <<= 1;
		}
		nRZHash::gCRC32Table[i] = crc;
	}
}

namespace nRZHash
{
#pragma code_seg(".text$00932F76")
	uint32_t CRC24_00932F76(const char *text, bool caseInsensitive)
	{
		if (!gbInitialized)
			cRZHashStringCRCInitializer();

		uint32_t crc = 0x00B704CE;
		for (; *text; ++text)
		{
			int c = *text;
			if (caseInsensitive)
				c = tolower(c);
			crc = (crc << 8) ^ gCRC24Table[((crc >> 16) ^ c) & 0xFF];
		}
		return crc & 0xFFFFFF;
	}

#pragma code_seg(".text$00932FCF")
	uint32_t CRC32_00932F76(const unsigned char *data, uint32_t length)
	{
		if (!gbInitialized)
			cRZHashStringCRCInitializer();

		uint32_t crc = 0xFFFFFFFF;
		while (length--)
			crc = gCRC32Table[((crc >> 24) ^ *data++) & 0xFF] ^ (crc << 8);
		return crc;
	}
}
