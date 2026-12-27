// flags: o1
// Chunked bitmap pool (512 KB chunks, 16 KB slots): Free(address, n) returns 2^(n-14) slots.
#include <map>
#include <utility>

typedef unsigned int u32_0090D5DB;
void *RZHeapAlloc_0090D5DB(unsigned int n);  // 0x0090CF72
void RZHeapFree2_0090D5DB(void *p, unsigned n);  // 0x0090CF86
template <class T> struct HA_0090D5DB : public std::allocator<T>
{
	template <class U> struct rebind { typedef HA_0090D5DB<U> other; };
	HA_0090D5DB() {}
	HA_0090D5DB(const HA_0090D5DB &) {}
	template <class U> HA_0090D5DB(const HA_0090D5DB<U> &) {}
	T *allocate(size_t n, const void * = 0) { return (T *)RZHeapAlloc_0090D5DB(n * sizeof(T)); }
	void deallocate(T *p, size_t n) { RZHeapFree2_0090D5DB(p, n); }
};
typedef std::map<u32_0090D5DB, u32_0090D5DB, std::less<u32_0090D5DB>, HA_0090D5DB<std::pair<const u32_0090D5DB, u32_0090D5DB> > > MapU_0090D5DB;

struct cPoolA_0090D5DB
{
	virtual u32_0090D5DB AllocChunk_0090D5DB(u32_0090D5DB *used);           // slot 0
	virtual void FreeChunk_0090D5DB(u32_0090D5DB *bits, u32_0090D5DB base); // slot 1
	MapU_0090D5DB partial;              // +0x04 chunks with free slots: base -> used-slot bitmap
	MapU_0090D5DB full;                 // +0x10 chunks with every slot in use
	u32_0090D5DB cursor;                // +0x1c next slot index to try
	MapU_0090D5DB::iterator current;    // +0x20 chunk to try first
	void Free(u32_0090D5DB address, u32_0090D5DB n);
	void ClearBits_0090D5DB(u32_0090D5DB *bits, u32_0090D5DB offset, u32_0090D5DB n);
};

#pragma code_seg(".text$0090D5DB")
void cPoolA_0090D5DB::Free(u32_0090D5DB address, u32_0090D5DB n)
{
	MapU_0090D5DB::iterator it = partial.upper_bound(address);
	if (it != partial.begin())
	{
		--it;
		u32_0090D5DB offset = address - it->first;
		if (offset < 0x80000)
		{
			ClearBits_0090D5DB(&it->second, offset, n);
			if (it->second == 0)
			{
				FreeChunk_0090D5DB(&it->second, it->first);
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
		u32_0090D5DB offset = address - it->first;
		if (offset < 0x80000)
		{
			ClearBits_0090D5DB(&it->second, offset, n);
			partial.insert(*it);
			full.erase(it);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
