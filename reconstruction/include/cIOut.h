#ifndef SC4_CIOUT_H
#define SC4_CIOUT_H

#include "gzcom.h"

// the input / output streams (the same slot numbers, different arguments)
struct cIOut : public cIGZUnknown
{
	virtual void S3() = 0; virtual void S4() = 0;
	virtual bool PutU8(uint8_t v) = 0;       // 5
	virtual void S6() = 0;
	virtual bool PutU16(uint32_t v) = 0;      // 7
	virtual void S8() = 0;
	virtual bool PutU32(uint32_t v) = 0;      // 9
	virtual void S10() = 0; virtual void S11() = 0;
	virtual bool PutFloat(float v) = 0;       // 12
	virtual void S13() = 0; virtual void S14() = 0;
	virtual bool PutString(void *s) = 0;      // 15
};

#endif
