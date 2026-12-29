#ifndef SC4_CIGZDRAWSYSTEM_H
#define SC4_CIGZDRAWSYSTEM_H
// cIGZDrawSystem (IID 0x4B2EA3B3): makes private buffers and drawing engines ("cIGZWinSurfaceFactory" in the private copies).
// Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll).
#include "gzcom.h"

class cIGZBuffer;
class cIGZBufferHardwareCache;
class cIGZDrawContextEngine;
class cIGZDrawContextEngineFactory;

class cIGZDrawSystem : public cIGZUnknown
{
public:
	virtual void AddEngine(cIGZDrawContextEngineFactory *factory) = 0;   // slot 3
	virtual bool CreateEngine(cIGZUnknown *owner, cIGZDrawContextEngine **engine) = 0;
	virtual bool CreatePrivateBuffer(cIGZBuffer **buffer, int32_t width, int32_t height, uint32_t colorType) = 0;   // slot 5
	virtual void RegisterBufferCache(cIGZBufferHardwareCache *cache) = 0;
	virtual void UnregisterBufferCache(cIGZBufferHardwareCache *cache) = 0;
	virtual void FlushOldBufferCaches(uint32_t age) = 0;
	virtual void FlushBufferCaches() = 0;
	virtual uint32_t GetBufferCacheClock() = 0;   // slot 10
};

#endif
