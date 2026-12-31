#ifndef SC4_TEXTTREE_H
#define SC4_TEXTTREE_H

#include "gzcom.h"

struct tExtNode;

class tExtTree
{
public:
	tExtTree();     // 0x0097B2CF
	~tExtTree();    // 0x00671290
	void Clear();   // 0x0066F8A0
	struct tExtNode *header;
	uint32_t size;
	uint32_t pad;
};

#endif
