// cSTETerrain::ReadMiscTexturesForTerrainTypes_0074C800: the texture ids for cliffs and
// beaches of each terrain type; every texture used by a type goes into its sorted list.
#include <list>
#include <string>
#include "cRZString.h"
#include "cRZIniFile.h"
// codegen-only: the game's library copies char * ranges byte by byte (see its out-of-line range
// constructor at 0x00408420) and only const char * ranges with memmove (0x00407FA0).
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }


uint32_t RZStringToUint_0074C800(const char *text);              // 0x0090FE93

extern cRZString gTerrainTypeNames_0074C800[];                   // 0x00B4BC64, one terrain type
extern uint32_t gBeachTextures_0074C800[];                       // 0x00B4B410
extern uint32_t gLowCliffTextures_0074C800[];                    // 0x00B4B414
extern uint32_t gHighCliffTextures_0074C800[];                   // 0x00B4B418
extern std::list<uint32_t> gTextureLists_0074C800[];             // 0x00B4BCD8

// (the same search and insertion stands nine times in the original)
inline void AddTexture_0074C800(std::list<uint32_t> &textures, uint32_t texture)
{
	std::list<uint32_t>::iterator it = textures.begin();
	for (; it != textures.end(); ++it)
	{
		if (*it == texture)
			return;
		if (*it > texture)
			break;
	}
	textures.insert(it, texture);
}

#pragma code_seg(".text$0074C800")
void ReadMiscTexturesForTerrainTypes_0074C800(cRZIniFile *iniFile)
{
	cRZString value;
	cRZString suffix("MiscTextures");
	for (int i = 0; i < 1; ++i)
	{
		cRZString section(gTerrainTypeNames_0074C800[i] + suffix);
		if (iniFile->ReadEntry(section.ToChar(), "HighCliff", value))
		{
			uint32_t texture = RZStringToUint_0074C800(value.ToChar());
			gHighCliffTextures_0074C800[i] = texture;
			AddTexture_0074C800(gTextureLists_0074C800[i], texture);
		}
		if (iniFile->ReadEntry(section.ToChar(), "LowCliff", value))
		{
			uint32_t texture = RZStringToUint_0074C800(value.ToChar());
			gLowCliffTextures_0074C800[i] = texture;
			AddTexture_0074C800(gTextureLists_0074C800[i], texture);
		}
		if (iniFile->ReadEntry(section.ToChar(), "Beach", value))
		{
			uint32_t texture = RZStringToUint_0074C800(value.ToChar());
			gBeachTextures_0074C800[i] = texture;
			AddTexture_0074C800(gTextureLists_0074C800[i], texture);
		}
		AddTexture_0074C800(gTextureLists_0074C800[i], 0x13);
		AddTexture_0074C800(gTextureLists_0074C800[i], 0x14);
		AddTexture_0074C800(gTextureLists_0074C800[i], 0xe0);
		AddTexture_0074C800(gTextureLists_0074C800[i], 0x11);
		AddTexture_0074C800(gTextureLists_0074C800[i], 0x10);
		AddTexture_0074C800(gTextureLists_0074C800[i], 0x15);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
