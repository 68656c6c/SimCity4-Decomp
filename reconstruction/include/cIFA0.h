#ifndef SC4_CIFA0_H
#define SC4_CIFA0_H

#include "gzcom.h"

struct cIDom;
struct cKey3;

class cIFA0 : public cIGZUnknown
{
public:
	virtual bool Call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) = 0;
	virtual cIGZUnknown *CreateWindowFromScript(const cKey3 *key, uint32_t x, uint32_t y) = 0;
	virtual cIGZUnknown *ExecuteScriptString(const cKey3 *k) = 0;
	virtual cIGZUnknown *ExecuteScriptFile(const cKey3 *k) = 0;
	virtual cIGZUnknown *ExecuteScriptResource(const cKey3 *k) = 0;
	virtual cIDom *GetScriptInterpreter() = 0;
	virtual cIGZUnknown *GetRef5C() = 0;
	virtual void SetResourceFactory(cIGZUnknown *p) = 0;
};

#endif
