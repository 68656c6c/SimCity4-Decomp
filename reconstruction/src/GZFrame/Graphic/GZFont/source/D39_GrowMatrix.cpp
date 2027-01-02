// flags: o1
// NM d1 font text helpers (class f151CC4_0 of the symbol table; layout and names inferred)
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
#include <string.h>
#pragma intrinsic(memset)

void *newSvc(uint32_t size);   // 0x005E55E0
void RZFree(void *p);          // 0x005E5620

template <class T> inline const T &Min(const T &a, const T &b) { return a < b ? a : b; }
struct GrowBuf { void *mem; uint8_t *rows; uint32_t w, h, stride; };

#pragma function(memset)
#pragma code_seg(".text$0089632D")
// 0089632D grow a byte matrix (names inferred; __stdcall per ret 0xc)
bool __stdcall GrowMatrix(GrowBuf *b, uint32_t w, uint32_t h)
{
	if (w > b->w || h > b->h)
	{
		uint32_t size = (h + 4) * w;
		uint8_t *mem = (uint8_t *)newSvc(size);
		uint8_t *rows;
		memset(mem, 0, size);
		rows = mem + w * 2;
		if (b->rows)
		{
			uint32_t i = 0;
			if (b->h > 0)
			{
				uint8_t *d = rows;
				do
				{
					memcpy(d, b->rows + b->stride * i, b->w);
					d += w;
					i++;
				} while (i < b->h);
			}
			RZFree(b->mem);
		}
		b->mem = mem;
		b->rows = rows;
		b->w = w;
		b->h = h;
		b->stride = w;
	}
	return true;
}




#pragma code_seg()
