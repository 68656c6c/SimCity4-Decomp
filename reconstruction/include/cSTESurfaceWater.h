#ifndef SC4_CSTESURFACEWATER_H
#define SC4_CSTESURFACEWATER_H

// cSTESurfaceWater: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared. The fields are shown by 0x0073FE70 and the functions of cSTETerrain; their names are ours.
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISTESurfaceWater.h"
#include "cRZAutoRefCount.h"
#include "SC4Rect.h"

class cSTETerrain;

struct cSTEWaterVertex                                  // 0x24 bytes
{
	float depth;                                        // above the terrain, below zero on dry land
	char pad_0x04[0x18];
	float sediment;                                     // +0x1c, 0x00746AD0
	char pad_0x20[4];
};

class cSTESurfaceWater : public cISTESurfaceWater, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0073CD50
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	void ResetWaterToSeaLevel(const SC4Rect<int32_t> &area);   // 0x0073D180

	bool isInitialized;                                 // +0x0c
	uint32_t refCount;                                  // +0x10
	cRZAutoRefCount<cSTETerrain> terrain;               // +0x14
	std::vector<cSTEWaterVertex> vertices;              // +0x18
};

#endif
