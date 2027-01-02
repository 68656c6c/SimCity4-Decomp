// flags: o1
// Glyph-cache holder of the font object and its scale setter (inferred names).
#include <new>
#include "gzcom.h"
#include "cGlyphCache.h"

#pragma code_seg(".text$008982BA")
void cGlyphCache::Clear()
{
	delete[] buffer;
	buffer = 0;
	f4 = 0;
	f8 = 0;
	fc = 0;
	f10 = 0;
	f14 = 0;
	table.clear();
}

#pragma code_seg(".text$0089892E")
cGlyphCache::~cGlyphCache()
{
	Clear();
}

struct cScaledFont
{
	char unknown_0x00[0x70];
	float scale;                       // +0x70
	char pad_0x74[0x104 - 0x74];
	cGlyphCache cacheA;                // +0x104
	cGlyphCache cacheB;                // +0x130
	void SetAdvanceScaling(float v, int unused);
};

#pragma code_seg(".text$0089865F")
void cScaledFont::SetAdvanceScaling(float v, int unused)
{
	if (v < 0.1f)
		v = 0.1f;
	if (v > 10.0f)
		v = 10.0f;
	if (scale != v)
	{
		scale = v;
		cacheA.Clear();
		cacheB.Clear();
	}
}
#pragma code_seg()
