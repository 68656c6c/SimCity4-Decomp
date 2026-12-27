// flags: o1
// Chunked bitmap pool (one 32-slot bitmap each, 512-byte slots): Alloc(n) hands out 2^(n-9) slots.
#include <map>
#include <utility>

typedef unsigned int u32_0090D6AB;
void *RZHeapAlloc_0090D6AB(unsigned int n);  // 0x0090CF72
void RZHeapFree2_0090D6AB(void *p, unsigned n);  // 0x0090CF86
template <class T> struct HA_0090D6AB : public std::allocator<T>
{
	template <class U> struct rebind { typedef HA_0090D6AB<U> other; };
	HA_0090D6AB() {}
	HA_0090D6AB(const HA_0090D6AB &) {}
	template <class U> HA_0090D6AB(const HA_0090D6AB<U> &) {}
	T *allocate(size_t n, const void * = 0) { return (T *)RZHeapAlloc_0090D6AB(n * sizeof(T)); }
	void deallocate(T *p, size_t n) { RZHeapFree2_0090D6AB(p, n); }
};
typedef std::map<u32_0090D6AB, u32_0090D6AB, std::less<u32_0090D6AB>, HA_0090D6AB<std::pair<const u32_0090D6AB, u32_0090D6AB> > > MapU_0090D6AB;

struct cPoolB_0090D6AB
{
	virtual u32_0090D6AB AllocChunk_0090D6AB(u32_0090D6AB *used);           // slot 0
	virtual void FreeChunk_0090D6AB(u32_0090D6AB *bits, u32_0090D6AB base); // slot 1
	MapU_0090D6AB partial;              // +0x04 chunks with free slots: base -> used-slot bitmap
	MapU_0090D6AB full;                 // +0x10 chunks with every slot in use
	u32_0090D6AB cursor;                // +0x1c next slot index to try
	MapU_0090D6AB::iterator current;    // +0x20 chunk to try first
	u32_0090D6AB Alloc(u32_0090D6AB n);
};

#pragma code_seg(".text$0090D6AB")
u32_0090D6AB cPoolB_0090D6AB::Alloc(u32_0090D6AB n)
{
	for (;;)
	{
		if (current == partial.end())
			current = partial.begin();
		MapU_0090D6AB::iterator it = current;
		if (it != partial.end())
		{
			u32_0090D6AB slots = 1 << (n - 9);
			u32_0090D6AB next = cursor;   // read once: the loop below calls the iterator increment and never reloads +0x1c
			do
			{
				u32_0090D6AB mask = (1 << slots) - 1;
				u32_0090D6AB start = next & (0x1f << (n - 9)) & 0x1f;   // constant, but tested again for every chunk
				if (start)
					mask <<= start;
				for (u32_0090D6AB bit = 0; bit < 32; bit += slots)
				{
					if ((it->second & mask) == 0)
					{
						it->second |= mask;
						u32_0090D6AB index = bit + start;
						cursor = index + slots;
						current = it;
						u32_0090D6AB result = ((index * 0x200) & 0x3e00) + it->first;   // 512-byte slots in a 16 KB chunk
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
		u32_0090D6AB used = 0;
		u32_0090D6AB chunk = AllocChunk_0090D6AB(&used);
		if (!chunk)
			return 0;
		current = partial.insert(std::pair<const u32_0090D6AB, u32_0090D6AB>(chunk, used)).first;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
