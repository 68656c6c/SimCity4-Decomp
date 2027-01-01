#ifndef SC4_CSTMC_H
#define SC4_CSTMC_H

#include "gzcom.h"

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cGZSndSegmentDataSourceUTalk.
struct cStmC
{
	bool SetKey(const uint32_t *v);      // 5
	bool GetTriple(uint32_t *v);         // 6
	bool Unlock();                       // 22
	bool GetFlag4C();
	uint32_t GetDataSize();
	char *GetName();
	bool IsLocked();
	bool SetValue50(uint32_t v);
	bool SetFlag5C(bool value);

	char pad_0x00[0x24];
	uint32_t triple[3];
	char pad_0x30[0x38 - 0x30];
	char name[0x14];
	bool flag4C;
	char unknown_0x4d[3];
	uint32_t value50;
	char *buffer54;
	uint32_t lockCount;
	bool flag5C;
	bool flag5D;
	char pad_0x5e[0x70 - 0x5E];
	uint32_t value70;
};

#endif
