// nSGLDX7 texture manager (Mac: nSGLDX7::cTextureManager): texture record table, slot maps and
// the vector<sTexEntry_008DF330>/vector<sSlotMap_008DF330> template instances (/O2). Names inferred.
#include <vector>
typedef unsigned char u8_008DF330;
typedef unsigned short u16_008DF330;
typedef unsigned int u32_008DF330;
typedef int i32_008DF330;

void *operator new(size_t n);
void operator delete(void *p);

struct sTexLevel_008DF330
{
	u32_008DF330 a, b, c, d, e;
	sTexLevel_008DF330() { a = 0; d = 0; }
};

struct sTexEntry_008DF330   // 204 bytes
{
	sTexLevel_008DF330 lvl[9];
	i32_008DF330 width;       // +0xb4
	i32_008DF330 height;      // +0xb8
	u8_008DF330 valid;        // +0xbc
	u8_008DF330 pad1[3];
	u32_008DF330 fC0;
	u8_008DF330 flagC4;
	u8_008DF330 flagC5;
	u8_008DF330 paramC6;
	u8_008DF330 paramC7;
	u8_008DF330 paramC8;
	u8_008DF330 pad2[3];
	sTexEntry_008DF330() { valid = 0; }
};

// 256-bit slot allocator (48 bytes): buffer at +0, free count at +8, total at +0xc
struct sSlotMap_008DF330
{
	u8_008DF330 *buffer;
	u32_008DF330 pad4;
	i32_008DF330 freeCount;
	i32_008DF330 total;
	u32_008DF330 words[8];
	void FreeRange_008DF330(i32_008DF330 start, i32_008DF330 length);   // 0x008DE470
};

template<class T> inline const T &maxref_008DF330(const T &a, const T &b) { return a < b ? b : a; }

struct cTexTable_008DF330
{
	std::vector<sTexEntry_008DF330> entries;   // +0
	std::vector<sSlotMap_008DF330> maps;       // +0xc
	i32_008DF330 freeCount;                    // +0x18
	u32_008DF330 f1c, f20, f24;

	cTexTable_008DF330();
	~cTexTable_008DF330();
	void Resize(u32_008DF330 n);                         // 0x008DF260
	void Resize2_008DF330(u32_008DF330 n, const sTexEntry_008DF330 &v);    // 0x008DF1F0
	void FreeEntry_008DF330(u32_008DF330 tex);                    // 0x008DEA60
	bool Fn8DEB20_008DF330(u32_008DF330 tex, i32_008DF330 w, i32_008DF330 h);       // 0x008DEB20
	void Fn8DF330(i32_008DF330 n, u32_008DF330 *out);             // 0x008DF330
};




#pragma code_seg(".text$008DF330")
void cTexTable_008DF330::Fn8DF330(i32_008DF330 n, u32_008DF330 *out)
{
	if (n > freeCount)
	{
		Resize(entries.size() - freeCount + n);
		freeCount = n;
	}
	i32_008DF330 j = 0;
	i32_008DF330 i = 1;
	i32_008DF330 count = entries.size();
	for (; i < count && j < n; i++)
	{
		if (!entries[i].valid)
		{
			entries[i].valid = 1;
			entries[i].fC0 = 0;
			entries[i].flagC5 = 0;
			entries[i].paramC6 = 0;
			entries[i].paramC7 = 0;
			entries[i].paramC8 = 0;
			entries[i].width = 0;
			entries[i].height = 0;
			out[j] = i;
			j++;
			freeCount--;
		}
	}
}


#pragma code_seg()
template <int N> struct cAnchor_008DF330
{
	void Run(std::vector<sTexEntry_008DF330> &v, std::vector<sSlotMap_008DF330> &w, const sTexEntry_008DF330 &e, const sSlotMap_008DF330 &r, u32_008DF330 n)
	{
		v.push_back(e);
		v.insert(v.begin(), n, e);
		w.push_back(r);
		w.insert(w.begin(), n, r);
	}
};
template struct cAnchor_008DF330<0>;
// submitted: noratheexplora; model Claude Opus 5.6
