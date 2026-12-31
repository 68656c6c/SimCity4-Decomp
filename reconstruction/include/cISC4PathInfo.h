#ifndef SC4_CISC4PATHINFO_H
#define SC4_CISC4PATHINFO_H
// cISC4PathInfo: the paths that cars, trains and pedestrians follow on one network piece, 41 slots. Implementer: cSC4PathInfo (vtable 0x00A99E70).
// Names, order and arguments: the Mac class tables (work/gx/classtables, names/mac64_pairs.tsv); results: the matched functions of the vtable.
// A path key holds, from the top: 4 flag bits, 4 bits of path type, then one byte each for the lane, the entry edge and the exit edge.
// cl gives overloads their slots in the reverse order of their declarations.
#include <vector>
#include <hash_map>
#include "gzcom.h"
#include "cS3DVector3.h"
#include "SC4Rect.h"

class cISC4NetworkOccupant;
class cRZRandomSuper;

class cISC4PathInfo : public cIGZUnknown
{
public:
	// The names of these three types are ours.
	typedef std::vector<cS3DVector3> tPathPoints;
	struct tPath                  // members: 0x00540960, 0x005423D0 and 0x00540160
	{
		tPathPoints points;
		float length;             // +0x0c
		uint8_t flags;            // +0x10; 1: a junction path (0x0053F000), 2: an end is not on its edge (0x0053F6C0)
	};
	typedef std::hash_map<uint32_t, tPath> tPathMap;   // by path key

	// `pathType` is the enum cISC4PathInfo::tPathType in the Mac build; the names of its values are not known.
	virtual const tPathPoints *GetPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane, float *length) const = 0;   // slot 4
	virtual const tPathPoints *GetPath(uint32_t pathKey, float *length) const = 0;   // slot 3
	virtual const tPathPoints *GetBestPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, const cS3DVector3 &position, uint32_t *pathKey, float *length) const = 0;   // slot 5
	virtual std::vector<uint32_t> GetPathsNearStartPoint(int32_t pathType, const cS3DVector3 &position, uint8_t entryEdge, uint8_t exitEdge, float radius) const = 0;
	virtual std::vector<uint32_t> GetPathsNearEndPoint(int32_t pathType, const cS3DVector3 &position, uint8_t entryEdge, uint8_t exitEdge, float radius) const = 0;
	virtual const tPathPoints *GetRandomPath(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, cRZRandomSuper *random, float *length) const = 0;   // slot 8
	virtual const tPathPoints *GetRandomPathWildcard(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, cRZRandomSuper *random, uint32_t *pathKey, float *length) const = 0;   // 0xff as an edge stands for any
	virtual float GetPathLength(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const = 0;   // slot 11
	virtual float GetPathLength(uint32_t pathKey) const = 0;   // slot 10
	virtual int32_t GetLaneCount(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) const = 0;   // slot 12
	virtual bool IsIntersection(int32_t pathType) const = 0;
	virtual uint32_t GetPathsFromEntryEdge(int32_t pathType, uint8_t entryEdge, std::vector<uint32_t> &pathKeys) const = 0;
	virtual uint32_t GetPathsToExitEdge(int32_t pathType, uint8_t exitEdge, std::vector<uint32_t> &pathKeys) const = 0;
	virtual bool UseElevation() const = 0;   // slot 16
	virtual void SetUseElevationFlag(bool value) = 0;
	virtual bool GetDestinationPoint(const tPathPoints *path, const cS3DVector3 &position, cS3DVector3 &destination, int32_t &pointIndex) const = 0;
	virtual int32_t SnapPointToPath(cS3DVector3 &position, const tPathPoints *path) const = 0;
	virtual int32_t SnapPointToAnyPath(cS3DVector3 &position, int32_t pathType, uint32_t *pathKey) const = 0;   // slot 20; -1: no path
	virtual bool GetDispatchDestination(int32_t pathType, const cS3DVector3 &position, cS3DVector3 &destination, uint32_t *pathKey) const = 0;   // the midpoint farthest from `position` among the paths of this type
	virtual bool GetPathMidpoint(const tPathPoints *path, cS3DVector3 &midpoint) const = 0;
	virtual bool GetRandomPathPoint(uint32_t pathKey, cS3DVector3 &point) const = 0;
	virtual cISC4PathInfo *Clone() = 0;   // slot 24
	virtual cISC4PathInfo *CreateTransformedCopy(cISC4NetworkOccupant *occupant) = 0;
	virtual void RemoveWrongWayPaths(cISC4NetworkOccupant *occupant) = 0;
	virtual void InitializeNetworkConnectionBitmap(cISC4NetworkOccupant *occupant) = 0;
	virtual void OffsetBy(float x, float y, float z) = 0;   // slot 28
	virtual cISC4PathInfo *OffsetAndScissor(float x, float y, float z, const SC4Rect<float> &rect) = 0;
	virtual tPathMap *GetPathMap() = 0;
	virtual int32_t CopyPaths(uint8_t entryEdge, int32_t pathType, int32_t newPathType, bool reverse) = 0;
	virtual void MakeTunnelPaths(cISC4NetworkOccupant *from, cISC4NetworkOccupant *to) = 0;   // slot 32
	virtual int32_t GetStopPointCount(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const = 0;   // slot 34
	virtual int32_t GetStopPointCount(uint32_t pathKey) const = 0;   // slot 33
	virtual bool GetStopPoint(cS3DVector3 &point, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge, uint8_t lane) const = 0;   // slot 36
	virtual bool GetStopPoint(cS3DVector3 &point, uint32_t pathKey) const = 0;   // slot 35, pops 8 bytes
	virtual uint32_t GetCenterLane(int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) const = 0;   // slot 37; the result is a path key
	virtual bool GetJunctionKeys(int32_t pathType, uint8_t entryEdge, std::vector<uint32_t> &pathKeys) const = 0;
	virtual bool GetPathIntersection(uint32_t pathKey, const cS3DVector3 &start, const cS3DVector3 &direction, float minimumCosine, cS3DVector3 &point, uint32_t &otherPathKey, int32_t &pointIndex) const = 0;
	virtual bool VerifyPathEdges(cISC4NetworkOccupant *occupant) = 0;   // slot 40
};
#endif
