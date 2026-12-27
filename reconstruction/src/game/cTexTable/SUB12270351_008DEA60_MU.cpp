// nSGLDX7 texture manager (Mac: nSGLDX7::cTextureManager): texture record table, slot maps and
// the vector<sTexEntry_008DEA60>/vector<sSlotMap_008DEA60> template instances (/O2). Names inferred.
#include <vector>
typedef unsigned char u8_008DEA60;
typedef unsigned short u16_008DEA60;
typedef unsigned int u32_008DEA60;
typedef int i32_008DEA60;

void *operator new(size_t n);
void operator delete(void *p);

struct sTexLevel_008DEA60
{
	u32_008DEA60 a, b, c, d, e;
	sTexLevel_008DEA60() { a = 0; d = 0; }
};

struct sTexEntry_008DEA60   // 204 bytes
{
	sTexLevel_008DEA60 lvl[9];
	i32_008DEA60 width;       // +0xb4
	i32_008DEA60 height;      // +0xb8
	u8_008DEA60 valid;        // +0xbc
	u8_008DEA60 pad1[3];
	u32_008DEA60 fC0;
	u8_008DEA60 flagC4;
	u8_008DEA60 flagC5;
	u8_008DEA60 paramC6;
	u8_008DEA60 paramC7;
	u8_008DEA60 paramC8;
	u8_008DEA60 pad2[3];
	sTexEntry_008DEA60() { valid = 0; }
};

// 256-bit slot allocator (48 bytes): buffer at +0, free count at +8, total at +0xc
struct sSlotMap_008DEA60
{
	u8_008DEA60 *buffer;
	u32_008DEA60 pad4;
	i32_008DEA60 freeCount;
	i32_008DEA60 total;
	u32_008DEA60 words[8];
	void FreeRange(i32_008DEA60 start, i32_008DEA60 length);   // 0x008DE470
};

template<class T> inline const T &maxref_008DEA60(const T &a, const T &b) { return a < b ? b : a; }

struct cTexTable_008DEA60
{
	std::vector<sTexEntry_008DEA60> entries;   // +0
	std::vector<sSlotMap_008DEA60> maps;       // +0xc
	i32_008DEA60 freeCount;                    // +0x18
	u32_008DEA60 f1c, f20, f24;

	cTexTable_008DEA60();
	~cTexTable_008DEA60();
	void Resize(u32_008DEA60 n);                         // 0x008DF260
	void Resize2_008DEA60(u32_008DEA60 n, const sTexEntry_008DEA60 &v);    // 0x008DF1F0
	void FreeEntry(u32_008DEA60 tex);                    // 0x008DEA60
	bool Fn8DEB20_008DEA60(u32_008DEA60 tex, i32_008DEA60 w, i32_008DEA60 h);       // 0x008DEB20
	void Fn8DF330_008DEA60(i32_008DEA60 n, u32_008DEA60 *out);             // 0x008DF330
};

#pragma code_seg(".text$008DEA60")
void cTexTable_008DEA60::FreeEntry(u32_008DEA60 tex)
{
	sTexEntry_008DEA60 *e = &entries[tex];
	for (i32_008DEA60 i = 0; i < 9; i++)
	{
		sTexLevel_008DEA60 *l = &e->lvl[i];
		if (l->a)
		{
			sSlotMap_008DEA60 *m = &maps[l->b];
			m->FreeRange(l->c, ((e->width - 1) >> i) + 1);
			l->a = 0;
			if (m->freeCount == m->total)
			{
				i32_008DEA60 j = l->b; operator delete(maps[j].buffer); maps[j].buffer = 0; maps[j].freeCount = 0;
			}
		}
		operator delete((void *)l->d);
		l->d = 0;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
