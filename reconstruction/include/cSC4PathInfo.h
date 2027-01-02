#ifndef SC4_CSC4PATHINFO_H
#define SC4_CSC4PATHINFO_H
// cSC4PathInfo: the paths and stop points of one network piece, 0x3c bytes. Vtables 0x00A99E70 (cISC4PathInfo) and 0x00A99E38 (+0x04).
// Names of the virtual functions: see cISC4PathInfo.h. Base classes and members: the constructor 0x005407D0 and the copy constructor 0x005408B0.
// Size: 0x0053D0C0 makes the pages of the pool, 0x44 blocks of 0x3c bytes each.
#include "cISC4PathInfo.h"
#include "cGZPersistResourceImpl.h"
#include "RZNodePool.h"

extern cNodePool DAT_00b09fec;   // blocks for objects of this class

class cSC4PathInfo : public cISC4PathInfo, public cGZPersistResourceImpl
{
public:
	cSC4PathInfo();                             // 0x005407D0
	cSC4PathInfo(const cSC4PathInfo &other);    // 0x005408B0

	// `new` is expanded in 0x00540910, 0x00541AE0 and 0x00542800, `delete` in the deleting destructor 0x00540820.
	void *operator new(size_t) { return TakePoolBlock(DAT_00b09fec); }
	void operator delete(void *block) { FreePoolBlock<0x1000, 0x40000033>(DAT_00b09fec, block); }

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0053CFA0
	virtual uint32_t AddRef();                                  // 0x00808600
	virtual uint32_t Release();                                 // 0x00808610
	virtual const tPathPoints *GetPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane, float *length) const;   // 0x0053CFF0
	virtual const tPathPoints *GetPath(uint32_t pathKey, float *length) const;   // 0x0053DD30
	virtual const tPathPoints *GetBestPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, const cS3DVector3 &position, uint32_t *pathKey, float *length) const;   // 0x0053DF70
	virtual std::vector<uint32_t> GetPathsNearStartPoint(int32_t pathType, const cS3DVector3 &position, uint8_t entryEdge, uint8_t exitEdge, float radius) const;   // 0x0053E150
	virtual std::vector<uint32_t> GetPathsNearEndPoint(int32_t pathType, const cS3DVector3 &position, uint8_t entryEdge, uint8_t exitEdge, float radius) const;   // 0x0053E350
	virtual const tPathPoints *GetRandomPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, cRZRandomSuper *random, float *length) const;   // 0x0053FA40
	virtual const tPathPoints *GetRandomPathWildcard(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, cRZRandomSuper *random, uint32_t *pathKey, float *length) const;   // 0x0053FB80
	virtual float GetPathLength(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const;   // 0x0053D030
	virtual float GetPathLength(uint32_t pathKey) const;   // 0x0053DD90
	virtual int32_t GetLaneCount(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) const;   // 0x0053EAA0
	virtual bool IsIntersection(int32_t pathType) const;   // 0x0053D0A0
	virtual uint32_t GetPathsFromEntryEdge(int32_t pathType, uint8_t entryEdge, std::vector<uint32_t> &pathKeys) const;   // 0x0053E870
	virtual uint32_t GetPathsToExitEdge(int32_t pathType, uint8_t exitEdge, std::vector<uint32_t> &pathKeys) const;   // 0x0053E990
	virtual bool UseElevation() const;   // 0x005403A0
	virtual void SetUseElevationFlag(bool value);   // 0x005403B0
	virtual bool GetDestinationPoint(const tPathPoints *path, const cS3DVector3 &position, cS3DVector3 &destination, int32_t &pointIndex) const;   // 0x0053D6C0
	virtual int32_t SnapPointToPath(cS3DVector3 &position, const tPathPoints *path) const;   // 0x0053D2E0
	virtual int32_t SnapPointToAnyPath(cS3DVector3 &position, int32_t pathType, uint32_t *pathKey) const;   // 0x0053ECE0
	virtual bool GetDispatchDestination(int32_t pathType, const cS3DVector3 &position, cS3DVector3 &destination, uint32_t *pathKey) const;   // 0x0053EE90
	virtual bool GetPathMidpoint(const tPathPoints *path, cS3DVector3 &midpoint) const;   // 0x0053D890
	virtual bool GetRandomPathPoint(uint32_t pathKey, cS3DVector3 &point) const;   // 0x0053DA80
	virtual cISC4PathInfo *Clone();   // 0x00540910
	virtual cISC4PathInfo *CreateTransformedCopy(cISC4NetworkOccupant *occupant);   // 0x00540AC0
	virtual void RemoveWrongWayPaths(cISC4NetworkOccupant *occupant);   // 0x00541670
	virtual void InitializeNetworkConnectionBitmap(cISC4NetworkOccupant *occupant);   // 0x0053EBB0
	virtual void OffsetBy(float x, float y, float z);   // 0x0053EC40
	virtual cISC4PathInfo *OffsetAndScissor(float x, float y, float z, const SC4Rect<float> &rect);   // 0x00541AE0
	virtual tPathMap *GetPathMap();   // 0x008085F0
	virtual int32_t CopyPaths(uint8_t lane, int32_t pathType, int32_t newPathType, bool reverse);   // 0x005425C0
	virtual void MakeTunnelPaths(cISC4NetworkOccupant *from, cISC4NetworkOccupant *to);   // 0x0053FD70
	virtual uint32_t GetStopPointCount(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const;   // 0x0053E550
	virtual uint32_t GetStopPointCount(uint32_t pathKey) const;   // 0x0053E650
	virtual bool GetStopPoint(cS3DVector3 &point, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const;   // 0x0053D060
	virtual bool GetStopPoint(cS3DVector3 &point, uint32_t pathKey) const;   // 0x0053E740
	virtual uint32_t GetCenterLane(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) const;   // 0x0053F100
	virtual bool GetJunctionKeys(int32_t pathType, uint8_t entryEdge, std::vector<uint32_t> &pathKeys) const;   // 0x0053F000
	virtual bool GetPathIntersection(uint32_t pathKey, const cS3DVector3 &start, const cS3DVector3 &direction, float minimumCosine, cS3DVector3 &point, uint32_t &otherPathKey, int32_t &pointIndex) const;   // 0x0053F360
	virtual bool VerifyPathEdges(cISC4NetworkOccupant *occupant);   // 0x0053F6C0

	uint32_t GetUniquePathKey(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, int32_t lane) const;   // 0x0053DDE0
	void RemoveDuplicatePaths();                // 0x005403F0
	tPath *NewPath(uint32_t pathKey);           // 0x00540960
	// The names of these functions are ours.
	int32_t GetHighestLane(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge);   // 0x0053EB30, does not use its arguments
	bool AddPathPoint(const cS3DVector3 &point, uint32_t pathKey);                   // 0x00540A00
	void AddReversedPaths();                                                         // 0x005423D0
	tPath *AddPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane);   // 0x00542880
	bool AddStop(const cS3DVector3 &position, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane, bool flipped);   // 0x005428B0

	// The names of the members are ours.
	tPathMap paths;                    // +0x1c; a stop point is an entry with bit 28 of the key set and one point
	uint8_t flags;                     // +0x30; 1: use the elevation of the points, 2: any path type has an intersection
	bool isIntersection[8];            // +0x31, by path type (0x0053D0A0 reads it, 0x00540A00 sets it; the constructors clear and copy eight)
};
#endif
