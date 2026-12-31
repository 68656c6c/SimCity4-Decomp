// nSGLDX7 texture manager (/O2): releases a list of texture ids (see dec/f54_tex_nm.cpp for the
// table model). Names inferred.
#include <vector>
#include "sTexEntry.h"
#include "sSlotMap.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;

void *operator new(size_t n);
void operator delete(void *p);

struct cTexTable136
{
	std::vector<sTexEntry> entries;   // +0
	std::vector<sSlotMap> maps;       // +0xc
	i32 freeCount;                    // +0x18
	u32 f1c, f20, f24;

	void FreeEntry(u32 tex);          // 0x008DEA60
	bool DeleteTextures(u32 count, const u32 *textures, u32 stageTex);   // 0x008DEBA0
};

#pragma code_seg(".text$008DEBA0")
bool cTexTable136::DeleteTextures(u32 count, const u32 *textures, u32 stageTex)
{
	bool hit = false;
	for (; count; count--, textures++)
	{
		if (*textures)
		{
			FreeEntry(*textures);
			freeCount++;
			if (*textures == stageTex)
				hit = true;
			entries[*textures].valid = 0;
			entries[*textures].fC0 = 0;
		}
	}
	return hit;
}
#pragma code_seg()
