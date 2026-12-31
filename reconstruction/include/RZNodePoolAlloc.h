#ifndef SC4_RZNODEPOOLALLOC_H
#define SC4_RZNODEPOOLALLOC_H

// Taking a block from the pool of RZNodePool.h: the pages of one block size, with the page that blocks are taken from now. Names are ours.
#include "RZNodePool.h"

struct cNodePool : cPoolPages
{
	int pad_0x00;
	sPoolPageHeader *page;   // +0x04, the page with free blocks

	void *TakeBlock();       // 0x0090CF9A: a block of the next page with free blocks, or of a new page
};

inline void *TakePoolBlock(cNodePool &pool)
{
	void *block = pool.page->freeList;
	if (!block)
		block = pool.TakeBlock();
	pool.page->freeList = *static_cast<void **>(block);
	pool.page->used++;
	return block;
}

#endif
