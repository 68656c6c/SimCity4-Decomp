#ifndef SC4_CF99LOCKI_H
#define SC4_CF99LOCKI_H

typedef unsigned int u32;

struct cF99LockI
{
	virtual void v0() = 0;
	virtual u32 Lock() = 0;
	virtual u32 Unlock() = 0;
};

#endif
