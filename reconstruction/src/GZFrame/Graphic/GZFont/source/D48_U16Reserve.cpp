// flags: o1
// vector<unsigned short> with the framework's own 16-bit allocator
// (names inferred): reserve and the allocate-and-copy helper.
#include "gzcom.h"
#include "cW16Alloc.h"

void __cdecl RZSTLFree(void *p);   // 0x0090CF63

struct sU16Vec2
{
	unsigned short *first;
	unsigned short *last;
	unsigned short *cap;      // +8 (the empty allocator shares this address)
	unsigned short *AllocCopy(uint32_t n, unsigned short *a, unsigned short *b);   // 0x00897FC2
	void Reserve(uint32_t n);                                                       // 0x008986E3
};


#pragma code_seg(".text$008986E3")
void sU16Vec2::Reserve(uint32_t n)
{
	unsigned short **pc = &cap;
	if ((uint32_t)(*pc - first) < n)
	{
		uint32_t sz = last - first;
		unsigned short *p;
		if (first)
		{
			p = AllocCopy(n, first, last);
			if (first)
				RZSTLFree(first);
		}
		else
			p = ((cW16Alloc *)pc)->Allocate(n);
		last = p + sz;
		first = p;
		cap = first + n;
	}
}
#pragma code_seg()
