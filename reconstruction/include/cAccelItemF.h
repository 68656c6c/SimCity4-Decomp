#ifndef SC4_CACCELITEMF_H
#define SC4_CACCELITEMF_H

#include "cGZMessage.h"

typedef void (*AccelCallback)(uint32_t a, uint32_t b);

class cAccelItemF
{
public:
	cAccelItemF(uint32_t a1, cIGZUnknown *a2, cIGZUnknown *a3, uint32_t a4, uint32_t a5, uint32_t a6,
		uint32_t a7, uint32_t a8, const cGZMessage *a9, AccelCallback a10, uint32_t a11);   // 0x009D60CD
	virtual ~cAccelItemF();   // 0x009D603B (0x009D6169 deleting)

	uint32_t f04, f08;
	cIGZUnknown *u1;     // +0x0C
	cIGZUnknown *u2;     // +0x10
	int32_t f14, f18, f1C, f20;
	uint32_t f24, f28, f2C, f30;
	cGZMessage msg;      // +0x34
	AccelCallback cb;    // +0x44
	uint32_t cbData;     // +0x48
	int32_t Right() const { return f1C; }
};

#endif
