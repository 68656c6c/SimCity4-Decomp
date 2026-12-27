// flags: o1
// Chunked bitmap pool (512 KB chunks, 16 KB slots): Alloc(n) hands out 2^(n-14) slots.
#include <map>
#include <utility>

typedef unsigned int u32_0090D494;
void *RZHeapAlloc_0090D494(unsigned int n);  // 0x0090CF72
void RZHeapFree2_0090D494(void *p, unsigned n);  // 0x0090CF86
template <class T> struct HA_0090D494 : public std::allocator<T>
{
	template <class U> struct rebind { typedef HA_0090D494<U> other; };
	HA_0090D494() {}
	HA_0090D494(const HA_0090D494 &) {}
	template <class U> HA_0090D494(const HA_0090D494<U> &) {}
	T *allocate(size_t n, const void * = 0) { return (T *)RZHeapAlloc_0090D494(n * sizeof(T)); }
	void deallocate(T *p, size_t n) { RZHeapFree2_0090D494(p, n); }
};
typedef std::map<u32_0090D494, u32_0090D494, std::less<u32_0090D494>, HA_0090D494<std::pair<const u32_0090D494, u32_0090D494> > > MapU_0090D494;

struct cPoolA_0090D494
{
	virtual u32_0090D494 AllocChunk_0090D494(u32_0090D494 *used);           // slot 0
	virtual void FreeChunk_0090D494(u32_0090D494 *bits, u32_0090D494 base); // slot 1
	MapU_0090D494 partial;              // +0x04 chunks with free slots: base -> used-slot bitmap
	MapU_0090D494 full;                 // +0x10 chunks with every slot in use
	u32_0090D494 cursor;                // +0x1c next slot index to try
	MapU_0090D494::iterator current;    // +0x20 chunk to try first
	u32_0090D494 Alloc(u32_0090D494 n);
};

#pragma code_seg(".text$0090D494")
u32_0090D494 cPoolA_0090D494::Alloc(u32_0090D494 n)
{
	for (;;)
	{
		if (current == partial.end())
			current = partial.begin();
		MapU_0090D494::iterator it = current;
		if (it != partial.end())
		{
			u32_0090D494 slots = 1 << (n - 14);
			u32_0090D494 next = cursor;   // read once: the loop below calls the iterator increment and never reloads +0x1c
			do
			{
				u32_0090D494 mask = (1 << slots) - 1;
				u32_0090D494 start = next & (0x1f << (n - 14)) & 0x1f;   // constant, but tested again for every chunk
				if (start)
					mask <<= start;
				for (u32_0090D494 bit = 0; bit < 32; bit += slots)
				{
					if ((it->second & mask) == 0)
					{
						it->second |= mask;
						u32_0090D494 index = bit + start;
						cursor = index + slots;
						current = it;
						u32_0090D494 result = ((index * 0x4000) & 0x7c000) + it->first;   // 16 KB slots in a 512 KB chunk
						if (it->second == 0xffffffff)
						{
							++current;
							full.insert(*it);
							partial.erase(it);
						}
						return result;
					}
					mask = (mask >> (32 - slots)) + (mask << slots);
				}
				++it;
				if (it == partial.end())
					it = partial.begin();
			} while (it != current);
		}
		u32_0090D494 used = 0;
		u32_0090D494 chunk = AllocChunk_0090D494(&used);
		if (!chunk)
			return 0;
		current = partial.insert(std::pair<const u32_0090D494, u32_0090D494>(chunk, used)).first;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
