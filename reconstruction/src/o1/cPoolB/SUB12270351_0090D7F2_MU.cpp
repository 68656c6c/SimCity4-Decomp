// flags: o1
// Chunked bitmap pool (16 KB chunks, 512 B slots): Free(address, n) returns 2^(n-9) slots.
#include <map>
#include <utility>

typedef unsigned int u32_0090D7F2;
void *RZHeapAlloc_0090D7F2(unsigned int n);  // 0x0090CF72
void RZHeapFree2_0090D7F2(void *p, unsigned n);  // 0x0090CF86
template <class T> struct HA_0090D7F2 : public std::allocator<T>
{
	template <class U> struct rebind { typedef HA_0090D7F2<U> other; };
	HA_0090D7F2() {}
	HA_0090D7F2(const HA_0090D7F2 &) {}
	template <class U> HA_0090D7F2(const HA_0090D7F2<U> &) {}
	T *allocate(size_t n, const void * = 0) { return (T *)RZHeapAlloc_0090D7F2(n * sizeof(T)); }
	void deallocate(T *p, size_t n) { RZHeapFree2_0090D7F2(p, n); }
};
typedef std::map<u32_0090D7F2, u32_0090D7F2, std::less<u32_0090D7F2>, HA_0090D7F2<std::pair<const u32_0090D7F2, u32_0090D7F2> > > MapU_0090D7F2;

struct cPoolB_0090D7F2
{
	virtual u32_0090D7F2 AllocChunk_0090D7F2(u32_0090D7F2 *used);           // slot 0
	virtual void FreeChunk_0090D7F2(u32_0090D7F2 *bits, u32_0090D7F2 base); // slot 1
	MapU_0090D7F2 partial;              // +0x04 chunks with free slots: base -> used-slot bitmap
	MapU_0090D7F2 full;                 // +0x10 chunks with every slot in use
	u32_0090D7F2 cursor;                // +0x1c next slot index to try
	MapU_0090D7F2::iterator current;    // +0x20 chunk to try first
	void Free(u32_0090D7F2 address, u32_0090D7F2 n);
	void ClearBits_0090D7F2(u32_0090D7F2 *bits, u32_0090D7F2 offset, u32_0090D7F2 n);
};

#pragma code_seg(".text$0090D7F2")
void cPoolB_0090D7F2::Free(u32_0090D7F2 address, u32_0090D7F2 n)
{
	MapU_0090D7F2::iterator it = partial.upper_bound(address);
	if (it != partial.begin())
	{
		--it;
		u32_0090D7F2 offset = address - it->first;
		if (offset < 0x4000)
		{
			ClearBits_0090D7F2(&it->second, offset, n);
			if (it->second == 0)
			{
				FreeChunk_0090D7F2(&it->second, it->first);
				if (it == current)
					++current;
				partial.erase(it);
			}
			return;
		}
	}
	it = full.upper_bound(address);
	if (it != full.begin())
	{
		--it;
		u32_0090D7F2 offset = address - it->first;
		if (offset < 0x4000)
		{
			ClearBits_0090D7F2(&it->second, offset, n);
			partial.insert(*it);
			full.erase(it);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
