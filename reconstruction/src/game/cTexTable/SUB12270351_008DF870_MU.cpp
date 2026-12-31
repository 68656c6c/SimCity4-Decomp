// nSGLDX7 texture manager table (cTexTable_008DF870 members; names inferred), declarations from the
// integrated DX7TexTable2.cpp: the sub-region upload of one texture level.
#include <vector>
#include <string.h>
#pragma intrinsic(memcpy)
#include "sTexEntry.h"
#include "sSlotMap.h"
typedef unsigned char u8_008DF870;
typedef unsigned int u32_008DF870;
typedef int i32_008DF870;

void *operator new(unsigned int n);

template<class T> inline const T &maxref_008DF870(const T &a, const T &b) { return a < b ? b : a; }

struct cTexTable_008DF870
{
	std::vector<sTexEntry> entries;   // +0
	std::vector<sSlotMap> maps;       // +0xc
	i32_008DF870 freeCount;                    // +0x18
	u32_008DF870 f1c, f20, f24;

	void Resize2_008DF870(u32_008DF870 n, const sTexEntry &v);    // 0x008DF1F0
	void Resize(u32_008DF870 n);                         // 0x008DF260
	bool SubUpload(u32_008DF870 tex, i32_008DF870 level, i32_008DF870 x, i32_008DF870 y, i32_008DF870 w, i32_008DF870 h, i32_008DF870 fmt, i32_008DF870 flag, const void *data, i32_008DF870 pitch);   // 0x008DF870
	bool Upload_008DF870(u32_008DF870 tex, i32_008DF870 level, i32_008DF870 x, i32_008DF870 y, i32_008DF870 w, i32_008DF870 h, i32_008DF870 fmt, i32_008DF870 flag, const void *data, i32_008DF870 pitch);   // 0x008DF550
	u32_008DF870 AllocMap_008DF870(i32_008DF870 h);                        // 0x008DF410
	void Refresh_008DF870(u32_008DF870 tex, i32_008DF870 level);           // 0x008DF7A0
	u32_008DF870 MarkDirty_008DF870(u32_008DF870 tex, i32_008DF870 level);          // 0x008DF820
};

#pragma code_seg(".text$008DF870")
bool cTexTable_008DF870::SubUpload(u32_008DF870 tex, i32_008DF870 level, i32_008DF870 x, i32_008DF870 y, i32_008DF870 w, i32_008DF870 h, i32_008DF870 fmt, i32_008DF870 flag, const void *data, i32_008DF870 pitch)
{
	sTexLevel *l = &entries[tex].lvl[level];
	bool blocks = fmt == 7 || fmt == 8 || fmt == 9;
	if (blocks)
	{
		i32_008DF870 lw = entries[tex].width >> level;
		i32_008DF870 lh = entries[tex].height >> level;
		if (level < 0 || (lw == 0 && lh == 0))
			return false;
		lw = maxref_008DF870(lw, 4);
		lh = maxref_008DF870(lh, 4);
		if ((x | y) < 0 || x + w > lw || y + h > lh || (w | h) < 0 || ((x | y | w | h) & 3))
			return false;
		bool dxt5 = fmt == 9;
		i32_008DF870 blockSize = dxt5 ? 16 : 8;
		x >>= 2;
		w >>= 2;
		h >>= 2;
		y >>= 2;
		pitch >>= 2;
		if (w == 0)
			w = 1;
		if (h == 0)
			h = 1;
		if (pitch == 0)
			pitch = 1;
		if (l->d == 0 || l->f10 != dxt5)
		{
			if (!l->Realloc(blockSize * w * h, dxt5))
				return false;
		}
		i32_008DF870 srcStride = blockSize * pitch;
		i32_008DF870 dstStride = (lw >> 2) * blockSize;
		const u8_008DF870 *src = (const u8_008DF870 *)data;
		u8_008DF870 *dst = l->d + dstStride * y + blockSize * x;
		if (h)
		{
			do
			{
				memcpy(dst, src, blockSize * w);
				src += srcStride;
				dst += dstStride;
				h--;
			} while (h);
		}
		l->f11 = 1;
		return true;
	}
	delete[] l->d;
	l->d = 0;
	return Upload_008DF870(tex, level, x, y, w, h, fmt, flag, data, pitch);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
