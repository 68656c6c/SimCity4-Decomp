#ifndef SC4_CIFA0_H
#define SC4_CIFA0_H

#include "gzcom.h"

struct cIDom;
struct cKey3;

class cIFA0 : public cIGZUnknown
{
public:
	virtual bool Call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual cIGZUnknown *Get(const cKey3 *key, uint32_t x, uint32_t y) = 0;
	virtual cIGZUnknown *M5(const cKey3 *k) = 0;
	virtual cIGZUnknown *M6(const cKey3 *k) = 0;
	virtual cIGZUnknown *M7(const cKey3 *k) = 0;
	virtual cIDom *GetDom() = 0;
	virtual cIGZUnknown *GetRef5C() = 0;
	virtual void SetRef5C(cIGZUnknown *p) = 0;
};

#endif
