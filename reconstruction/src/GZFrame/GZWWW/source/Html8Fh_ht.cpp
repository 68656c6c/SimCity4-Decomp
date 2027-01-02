// flags: o1
// cHW-area helpers: a cRZString-derived entry with an XH member at +0x14 and
// three owned cRZString copies at +0x28/+0x2C/+0x30 (names inferred).
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

// Hash table of cRZString-keyed nodes (names inferred): bucket array at +4..+8, the
// key of a node at +4 (the next link at +0). 0x8FE87E hashes a key (sum of signed bytes).
struct H7Node
{
	H7Node *next;
	cRZString key;
};

class H7Ht
{
public:
	void *f00;
	unsigned BktNum(const cRZString &k);     // 0x008FEA32
	unsigned Hash(const cRZString &k);       // 0x008FE87E
	H7Node **bktBeg;                          // +4
	H7Node **bktEnd;                          // +8
};

class H7It
{
public:
	H7Node *node;                             // +0
	H7Ht *ht;                                 // +4
	H7It &Incr();                             // 0x008FF7E7
	H7Node *FindNext();                       // 0x008FF123
};

#pragma code_seg(".text$008FEA32")
unsigned H7Ht::BktNum(const cRZString &k)
{
	return Hash(k) % (unsigned)(bktEnd - bktBeg);
}

#pragma code_seg(".text$008FF7E7")
H7It &H7It::Incr()
{
	if (!node->next)
		node = FindNext();
	else
		node = node->next;
	return *this;
}
#pragma code_seg()
