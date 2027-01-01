#ifndef SC4_CIDEVSTATE_H
#define SC4_CIDEVSTATE_H

#include "gzcom.h"

namespace nSGLDX7
{
class cIDevState
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t V3(uint32_t) = 0;
	virtual uint32_t GetField10(uint32_t index) = 0;
	virtual uint32_t GetField0C(uint32_t index) = 0;
	virtual void *Lock(uint32_t index, uint32_t count) = 0;
	virtual void *Alloc(uint32_t index, uint32_t count) = 0;
	virtual void ReleaseVertices(uint32_t index) = 0;
	virtual void DrawPrims(uint32_t index, uint32_t prim) = 0;
	virtual void DrawPrimsIndexed(uint32_t index, uint32_t prim, uint32_t idxCount, uint16_t *idx) = 0;
	virtual void RecreateAll() = 0;
};
}

#endif
