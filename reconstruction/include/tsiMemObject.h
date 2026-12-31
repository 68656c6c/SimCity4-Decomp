#ifndef SC4_TSIMEMOBJECT_H
#define SC4_TSIMEMOBJECT_H

typedef unsigned long uint32;

struct tsiMemObject {
	uint32 stamp1;          // 0xAB1500FF
	long numPointers;       // +4
	long maxPointers;       // +8
	void **base;            // +0xC
	jmp_buf env;            // +0x10
	void *cache[7];         // +0x50
	unsigned long cacheSize[7]; // +0x6C
	int cacheInUse[7];      // +0x88
	long nextSlot;          // +0xA4
	uint32 stamp2;          // +0xA8
	uint32 stamp3;          // +0xAC
};

#endif
