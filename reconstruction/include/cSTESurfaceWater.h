#ifndef SC4_CSTESURFACEWATER_H
#define SC4_CSTESURFACEWATER_H

// cSTESurfaceWater: the water on the terrain of the city (0x54 bytes). Class name, bases and functions are names of the Mac build unless marked; virtual
// functions: class tables 0x00AB3B00 (15 slots), 0x00AB3AE8 (cIGZSerializable) and 0x00AB3AD8 (cIGZMessageTarget2). Names of the fields are ours. They
// are shown by the constructor (0x0073DED0), Init() (0x0073FE70), Shutdown() (0x0073E990) and the functions named beside them.
#include <list>
#include <vector>
#include <stddef.h>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISTESurfaceWater.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSTETerrain.h"
#include "SC4CellRegion.h"
#include "SC4Rect.h"

class cIGZPersistDBSegment;
class cSC4SimGridUint16;

struct cSTEWaterVertex                                  // 0x24 bytes
{
	float depth;                                        // above the terrain, below zero on dry land; the mean of the last two steps of a flood
	float source;                                       // +0x04, water that a spring adds in each step, 0x0073D4D0, 0x0073EF00
	float stepDepth[2];                                 // +0x08, before and after a step, 0x0073EF00
	cS3DVector3 velocity;                               // +0x10, 0x0073D7C0
	float sediment;                                     // +0x1c, 0x00746AD0
	bool field_0x20;
};

class cSTESurfaceWater : public cISTESurfaceWater, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	cSTESurfaceWater();   // 0x0073DED0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0073CD50
	virtual uint32_t AddRef();
	virtual uint32_t Release();   // 0x0073CEC0

	// cISTESurfaceWater
	virtual bool Init();   // 0x0073FE70
	virtual bool Shutdown();   // 0x0073E990
	virtual float GetWaterDepthAtVertex(int32_t index) const;   // 0x0073D200
	virtual float GetWaterDepthForCell(int32_t x, int32_t z) const;   // 0x0073D210
	virtual bool IsNavigable(int32_t cellX, int32_t cellZ, int32_t radius, cISC4Lot *lot) const;   // 0x0073EBF0
	virtual bool IsNavigable(cS3DVector3 position, int32_t radius, cISC4Lot *lot) const;   // 0x0073CEF0
	virtual cISC4SimGrid<uint16_t> *GetBodyOfWaterMap() const;
	virtual float AltitudeAtWhichFloodingWillOccur(int32_t x, int32_t z);   // 0x0073D4F0
	virtual const cS3DVector3 &GetWaterVelocity(int32_t x, int32_t z);   // 0x0073D7C0
	virtual int32_t GetWaterType(int32_t x, int32_t z);   // 0x0073D7F0, 0: none, 2: above the sea level, 3: sea
	virtual bool HasDraftClearance(int32_t x, int32_t z);   // 0x0073CDB0
	virtual ~cSTESurfaceWater();   // 0x0073DF90

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x0073DD40
	virtual bool Read(cIGZIStream &stream);   // 0x00740490
	virtual uint32_t GetGZCLSID();   // 0x0073CD40

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00740160

	void AnimateWater();   // 0x0073FDD0
	void CreateSpring(int32_t index);   // 0x0073D4D0, name not certain
	void EndBrushScrub(uint32_t, uint32_t);   // 0x0073EBA0
	int32_t FindLocalMinimumOrWater(int32_t index);   // 0x0073D2B0, name not certain
	void FloodFillBodyOfWater(int32_t x, int32_t z, uint16_t bodyOfWater);   // 0x0073E630, name not certain
	void GetBasinVertices(int32_t start, float, float level, std::list<int32_t> &basin, std::list<int32_t> &shore, std::list<int32_t> &spill);   // 0x0073DFF0
	bool LoadWaterInfo(cIGZPersistDBSegment *segment);   // 0x00740060
	// The function that changes each vertex of the brush while water is animated. Otherwise it calls Rain_Static() and returns none.
	cSTETerrain::tBrushFunction Rain(int32_t index, cSTETerrain::tBrushContext &context, SC4Rect<int32_t> &area, float depth);   // 0x0073EAB0
	void Rain_Static(int32_t index, cSTETerrain::tBrushContext &context, SC4Rect<int32_t> &area, float depth);   // 0x0073E350
	void ResetWaterToSeaLevel(const SC4Rect<int32_t> &area);   // 0x0073D180
	bool SaveWaterInfo(cIGZPersistDBSegment *segment) const;   // 0x0073D090
	void UpdateBodiesOfWater();   // 0x0073EAF0
	void UpdateFloodWaters();   // 0x0073EF00
	void UpdateNeighborConnections();   // 0x0073D850

	class tVertices : public std::vector<cSTEWaterVertex>   // our name
	{
	public:
		void resize(uint32_t count);                    // 0x0073FE20, new vertices get the depth -1
	};
	class tFloats : public std::vector<float>           // our name
	{
	public:
		void resize(uint32_t count, const float &value);   // 0x00464130
		void resize(uint32_t count) { resize(count, 0.0f); }
	};

	bool isInitialized;                                 // +0x0c
	uint32_t refCount;                                  // +0x10
	cRZAutoRefCount<cSTETerrain> terrain;               // +0x14
	tVertices vertices;                                 // +0x18
	tFloats flowMarks;                                  // +0x24, 0x0073EF00, 0x0073EBA0 empties it
	std::list<int32_t> field_0x30;                      // nodes of 12 bytes, 0x0073DED0
	bool isAnimated;                                    // +0x34, 0x00740160, 0x0073EAB0
	int32_t currentStep;                                // +0x38, which stepDepth of a vertex is the old one, 0x0073EF00
	SC4CellRegion<int32_t> *region;                     // +0x3c, the vertices that UpdateFloodWaters() goes through
	tFloats field_0x40;                                 // one per vertex, 0x0073FE70
	cSC4SimGridUint16 *bodyOfWaterMap;                  // +0x4c, 0x0073EAF0
	bool areBodiesOfWaterOutdated;                      // +0x50, 0x00740160

private:
	struct CheckLayout;
};

struct cSTESurfaceWater::CheckLayout
{
	typedef char AtTerrain[offsetof(cSTESurfaceWater, terrain) == 0x14 ? 1 : -1];
	typedef char AtFlowMarks[offsetof(cSTESurfaceWater, flowMarks) == 0x24 ? 1 : -1];
	typedef char AtIsAnimated[offsetof(cSTESurfaceWater, isAnimated) == 0x34 ? 1 : -1];
	typedef char AtRegion[offsetof(cSTESurfaceWater, region) == 0x3c ? 1 : -1];
	typedef char AtBodyOfWaterMap[offsetof(cSTESurfaceWater, bodyOfWaterMap) == 0x4c ? 1 : -1];
	typedef char Size[sizeof(cSTESurfaceWater) == 0x54 ? 1 : -1];
	typedef char VertexSize[sizeof(cSTEWaterVertex) == 0x24 ? 1 : -1];
};

#endif
