#ifndef SC4_RZNODEPOOL_H
#define SC4_RZNODEPOOL_H

// The framework's allocator for small nodes: pages of 32 KB that hold blocks of one size.
// The names are ours; the layout is the one that all page constructors and frees share.

// a free block points to the next free one
template <int kBlockSize> struct sPoolBlock
{
	sPoolBlock *next;
	char data[kBlockSize - 4];
};

template <int kBlockSize, int kBlocks> struct sPoolPage
{
	int pad_0x00;
	int pad_0x04;
	sPoolBlock<kBlockSize> *freeList;      // +0x08
	int used;                              // +0x0C
	sPoolBlock<kBlockSize> blocks[kBlocks];
};

// what every page starts with, whatever its block size is
struct sPoolPageHeader
{
	int pad_0x00;
	int pad_0x04;
	void *freeList;                        // +0x08
	int used;                              // +0x0C
};

// the pages of one block size
struct cPoolPages
{
	void ReleasePage(sPoolPageHeader *page);   // 0x0090D031
	void ReusePage(sPoolPageHeader *page);     // 0x0090CFF9
};

// a block goes back to its page; an empty page is released, a page that was full gets blocks again
template <unsigned kPageSize, int kFullPage>
__forceinline void FreePoolBlock(cPoolPages &pages, void *block)
{
	sPoolPageHeader *page = reinterpret_cast<sPoolPageHeader *>(reinterpret_cast<unsigned>(block) & ~(kPageSize - 1));
	*static_cast<void **>(block) = page->freeList;
	page->freeList = block;
	int used = page->used - 1;
	page->used = used;
	if (used == 0)
		pages.ReleasePage(page);
	else if (used == kFullPage)
		pages.ReusePage(page);
}

// the pages of one block size, with the page that blocks are taken from now
struct cNodePool : cPoolPages
{
	int pad_0x00;
	sPoolPageHeader *page;   // +0x04, the page with free blocks

	void *TakeBlock();       // 0x0090CF9A: a block of the next page with free blocks, or of a new page

	void *Take()
	{
		void *block = page->freeList;
		if (!block)
			block = TakeBlock();
		page->freeList = *static_cast<void **>(block);
		page->used++;
		return block;
	}
};

inline void *TakePoolBlock(cNodePool &pool) { return pool.Take(); }

// The same pool where blocks go back to it through a free function of its own. kFullPage is the count of blocks a page still has in use after the
// first one of a full page went back; the bit 0x40000000 marks a page that is out of the list (ReusePage takes it in again).
template <unsigned kPageSize, int kFullPage>
struct cBlockPool : cNodePool
{
	void Free(void *block)
	{
		if (block)
			FreePoolBlock<kPageSize, kFullPage>(*this, block);
	}
};

void *PoolAlloc(unsigned size);            // 0x0090D8E0

// a new page: all blocks are linked, the first one is the first free one
template <int kBlockSize, int kBlocks>
__forceinline sPoolPage<kBlockSize, kBlocks> *NewPoolPage(unsigned size)
{
	sPoolPage<kBlockSize, kBlocks> *page = static_cast<sPoolPage<kBlockSize, kBlocks> *>(PoolAlloc(size));
	sPoolBlock<kBlockSize> *next = 0;
	sPoolBlock<kBlockSize> *first = 0;
	sPoolBlock<kBlockSize> *block = &page->blocks[kBlocks - 1];
	for (int i = 0; i < kBlocks; i++)
	{
		block->next = next;
		first = block;
		next = block;
		block = reinterpret_cast<sPoolBlock<kBlockSize> *>(reinterpret_cast<char *>(block) - sizeof(sPoolBlock<kBlockSize>));
	}
	page->freeList = first;
	page->used = 0;
	return page;
}

#endif
