#ifndef SC4_CTEELEM_H
#define SC4_CTEELEM_H

#include "cMsgStr.h"
#include "cTESel.h"

// one undo/redo record (0x3C bytes)
struct cTEElem
{
	void Fn9BF530(uint32_t v); // 0x9bf530
	cTEElem();   // 0x009BE9CE
	cTEElem(const cTEElem &other);   // 0x009BF530
	cTEElem &operator=(const cTEElem &other);   // 0x009BFF03
	cTEElem *CopyCtorCall(const cTEElem &other);   // 0x009BF530 (call alias)
	bool hasErase;       // +0
	int32_t erasePos;    // +4
	int32_t eraseLen;    // +8
	bool hasInsert;      // +0xC
	int32_t insertPos;   // +0x10
	cMsgStr insertText;  // +0x14
	cTESel sel;          // +0x28
	cTEElem *Dtor(int flags);   // 0x009BE9AF
};

#endif
