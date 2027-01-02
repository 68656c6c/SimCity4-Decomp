#ifndef SC4_CSC4TRAFFICNETWORKMAP_H
#define SC4_CSC4TRAFFICNETWORKMAP_H
// cSC4TrafficNetworkMap (0xa90 bytes, made in 0x004B42E0): which networks lie on the cells of the city, what drives on them, the signals of the
// intersections and the switches of the railway. SC4000/SC4000App/source/SC4TrafficNetworkMap.cpp in the Mac builds, which give the names of the
// functions unless marked. Bases and virtual functions: class tables 0x00A8FED8 (52 slots), 0x00A8FEC8 (cIGZMessageTarget), 0x00A8FEB8
// (cIGZMessageTarget2) and 0x00A8FEA0 (cIGZSerializable). Names of the fields are ours. They are shown by the constructor (0x004B3EB0),
// Write() and Read(), and the functions named beside them.
#include <stddef.h>
#include <hash_map>
#include <vector>
#include "RZNodePool.h"
#include "SC4Rect.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4TrafficNetworkMap.h"
#include "cRZRandom.h"
#include "cS3DVector3.h"
#include "cSC4OccupantFilter.h"

class cISC4OccupantManager;
class SC4ViewUtilities;

extern cBlockPool<0x2000, 0x40000045> DAT_00b09588;   // probably sTileInfoAllocator of the Mac build

inline void *cISC4TrafficNetworkMap::TileInfo::operator new(size_t) { return TakePoolBlock(DAT_00b09588); }
inline void cISC4TrafficNetworkMap::TileInfo::operator delete(void *block) { FreePoolBlock<0x2000, 0x40000045>(DAT_00b09588, block); }

// The pieces of road that the map keeps, and the traffic lights and crossing gates. Only the function that differs is declared.
class cTrafficNetworkFilter_NetworkMap : public cSC4OccupantFilter
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // 0x004ADEB0
};
class cStoplightPropFilter : public cSC4OccupantFilter
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // 0x004ADF00
};

class cSC4TrafficNetworkMap : public cISC4TrafficNetworkMap, public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	typedef std::hash_map<cISC4NetworkOccupant *, TrainJunctionArray, hash_cISC4NetworkOccupant> TrainJunctionMap;   // our name
	typedef std::hash_map<uint32_t, std::vector<cISC4NetworkOccupant *> > UnusableRoadsMap;                     // our name

	cSC4TrafficNetworkMap();   // 0x004B3EB0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004AE350
	virtual uint32_t AddRef();    // 0x00695330
	virtual uint32_t Release();   // 0x004AFAA0

	// cISC4TrafficNetworkMap
	virtual bool Init();                            // 0x004AE4E0
	virtual bool Shutdown();                        // 0x004B4000
	virtual bool HandleTuningParametersChanged();   // 0x004B1090
	virtual uint8_t ChooseWeightedEdge(const float *edgeWeights, uint8_t *edgeOrder);   // 0x004AE200
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z) const;   // 0x004AE140
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z, float lowest, float highest) const;   // 0x004AE160
	virtual cISC4NetworkOccupant *FindNetworkOccupant(const float *position) const;   // 0x004AF970
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z, uint32_t networkFlags, bool searchAll) const;   // 0x004B0B20, Mac name, given to this address by its slot
	virtual cISC4NetworkOccupant *FindNetworkOccupant(const float *position, uint32_t networkFlags, bool searchAll) const;   // 0x004AE190
	virtual TileInfo *FindNetworkTile(int32_t x, int32_t z, float lowest, float highest) const;   // 0x004AFA10
	virtual TileInfo *GetTileInfoAtCell(int32_t x, int32_t z) const;       // 0x004B3AC0
	virtual TileInfo *SafeGetTileInfoAtCell(int32_t x, int32_t z) const;   // 0x004AE0C0
	virtual TileInfo *GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *occupant, uint8_t edge, bool onlyConnected, int32_t pathType) const;   // 0x004AF7C0
	virtual TileInfo *GetTileInfoByNetwork(cISC4NetworkOccupant *occupant) const;   // 0x004AE0F0
	virtual const SC4Rect<int32_t> &GetVisibleCellRect() const;   // 0x00520060
	virtual float GetRoadAltitude(float x, float z) const;        // 0x004AF630
	virtual float *GetLaneTick(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge);   // 0x004B4AF0
	virtual float *GetAutosPerSecond(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge);   // 0x004B4BF0
	virtual float *GetAutosPerSecond(cISC4NetworkOccupant *occupant, int32_t pathType);   // 0x004B2970
	virtual uint16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge);   // 0x004AE1D0
	virtual uint16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, uint32_t pathKey);   // 0x004B4CF0
	virtual uint16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t pathType);   // 0x004B28C0
	virtual bool GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, cISC4Occupant *occupant, int32_t searchDistance, int32_t excludedDistance, uint32_t networkFlags);   // 0x004B2D10
	virtual bool GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, const SC4Rect<int32_t> &cells, int32_t searchDistance, int32_t excludedDistance, uint32_t networkFlags);   // 0x004B2A20
	virtual uint16_t GetAutomataCountForLane(cISC4NetworkOccupant *occupant, uint32_t pathKey);   // 0x004B0000
	virtual bool ConnectionExists(int32_t x, int32_t z, uint8_t entryEdge, uint8_t exitEdge, int32_t pathType) const;   // 0x004AE030
	virtual bool ConnectionExists(cISC4NetworkOccupant *occupant, uint8_t entryEdge, uint8_t exitEdge, int32_t pathType) const;   // 0x004AE090
	virtual bool EnterNetwork(cSC4TrafficAutomaton *automaton, cISC4NetworkOccupant *occupant);   // 0x004B1C00
	virtual bool ExitNetwork(cSC4TrafficAutomaton *automaton, cISC4NetworkOccupant *occupant, uint32_t pathKey);   // 0x004B02A0
	virtual void TickIntersections(float elapsed);   // 0x004B2F70, in ms
	virtual int32_t CheckIntersection(cISC4NetworkOccupant *occupant, cSC4TrafficAutomaton *automaton, uint32_t pathKey, float &timeInState);   // 0x004B06F0
	virtual bool IsIntersection(cISC4NetworkOccupant *occupant);       // 0x004AE000
	virtual IntersectionMap &GetIntersectionMap();                     // 0x007FF0E0
	virtual void UpdateIntersection(cISC4NetworkOccupant *occupant);   // 0x004B27E0
	virtual void SwitchStoplightStates(cISC4PropOccupant *stoplight);  // 0x004B0A00
	virtual void MarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z);     // 0x004B19F0
	virtual void UnmarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z);   // 0x004B0840
	virtual uint32_t GetTrainJunctionPath(cISC4NetworkOccupant *occupant, uint8_t edge) const;   // 0x004B0930
	virtual int32_t GetTrainJunctionKeys(cISC4NetworkOccupant *occupant, uint8_t edge, std::vector<uint32_t> &keys, uint16_t &current) const;   // 0x004B1B60
	virtual bool ToggleTrainJunction(cISC4NetworkOccupant *occupant);   // 0x004B0990
	virtual bool ConstrainPointToNetworkTile(cS3DVector3 &position, uint32_t networkFlags) const;   // 0x004AF000
	virtual bool ConstrainVectorToNetworkTile(const cS3DVector3 &from, cS3DVector3 &to, uint32_t networkFlags) const;   // 0x004AF260

	// cIGZMessageTarget
	virtual bool DoMessage(cGZMessage &message);      // 0x005DEB40

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);    // 0x004B0C10

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x004B1CE0
	virtual bool Read(cIGZIStream &stream);    // 0x004B4DE0
	virtual uint32_t GetGZCLSID();             // 0x004B3AB0

	virtual ~cSC4TrafficNetworkMap();   // 0x004B3A30; slot 45 has 0x004B3FE0, which also frees the memory
	virtual bool HandleViewChanged();   // 0x004B04F0
	virtual bool HandleInsertNetworkOccupant(cISC4NetworkOccupant *occupant);              // 0x004B3380
	virtual bool HandleNetworkOccupantUsable(cISC4NetworkOccupant *occupant, bool removeFromUnusable);   // 0x004B4710
	virtual bool HandleRemoveNetworkOccupant(cISC4NetworkOccupant *occupant);              // 0x004B4120
	virtual bool HandlePostCityInit();                                                     // 0x004B48B0   slot 50
	virtual void DoAnimationTick(uint32_t time, float elapsed);                            // 0x004B01C0, in ms

	void InitializeTunnelPaths();    // 0x004ADF50
	void GarbageCollectPathInfo();   // 0x004AE6D0, for at most 5 ms
	void UpdateIntersectionProps(cISC4NetworkOccupant *occupant, IntersectionArray &intersection, bool immediately);   // 0x004AE850
	void InitializeIntersectionEdge(cISC4NetworkOccupant *occupant, cISC4NetworkOccupant *neighbor, IntersectionArray &intersection, IntersectionInfo &side, uint8_t edge);   // 0x004AE9E0
	bool CheckCellOccupancy(int32_t x, int32_t z, uint8_t edge, TileInfo &tile);   // 0x004AEC70
	void WalkNeighborOccupancy(cISC4NetworkOccupant *occupant, uint8_t edge, uint8_t depth, uint16_t &traffic);   // 0x004AEE70, for at most depth pieces
	void ReleaseTileInfo(TileInfo *tile);   // 0x004AFB10, gives back what the tile refers to
	void TickSingleIntersection(cISC4NetworkOccupant *occupant, IntersectionArray &intersection, float elapsed);   // 0x004AFB80, in seconds
	void InitializeIntersection(cISC4NetworkOccupant *occupant, IntersectionMap::iterator intersection);           // 0x004AFC20
	void UpdateRoadNeighborInfo(cISC4NetworkOccupant *occupant, TileInfo &tile);       // 0x004AFCE0
	void UpdateNetworkOccupancyInfo(cISC4NetworkOccupant *occupant, TileInfo &tile);   // 0x004AFE50
	void UpdateIntersectionTiming(cISC4NetworkOccupant *occupant, IntersectionArray &intersection);   // 0x004B1110
	void ReleaseIntersectionProps(std::vector<cISC4PropOccupant *> &props);   // 0x004B19A0, our name
	void InitIntersectionProps(cISC4NetworkOccupant *occupant, IntersectionArray &intersection);   // 0x004B2640
	void UpdateIntersectionMap();                                // 0x004B2830
	void RemoveUnusableNetworkOccupant(cISC4NetworkOccupant *occupant, SC4Rect<int32_t> *cells);   // 0x004B34A0
	void ClearUnusableRoadsMap();                                // 0x004B3580
	void RemoveIntersection(cISC4NetworkOccupant *occupant);     // 0x004B3620
	void ClearIntersectionMap();                                 // 0x004B36E0
	void ClearNetworkTileInfo();                                 // 0x004B3B40
	void RemoveTrainJunction(cISC4NetworkOccupant *occupant);    // 0x004B3C80
	void ClearTrainJunctionMap();                                // 0x004B3CE0
	void AddIntersection(cISC4NetworkOccupant *occupant);        // 0x004B4300
	void AddTrainJunction(cISC4NetworkOccupant *occupant);       // 0x004B44F0

	bool initialized;              // +0x10
	uint32_t refCount;             // +0x14
	TileInfo **tiles;              // +0x18, GetTileInfoAtCell()
	int32_t cellCountX;            // +0x1c
	int32_t cellCountZ;            // +0x20
	uint8_t rowShift;              // +0x24, a row of tiles has 1 << rowShift cells
	bool isLoaded;                 // +0x25, set by Read(); Init() and HandlePostCityInit() look at it
	IntersectionMap intersections;      // +0x28, GetIntersectionMap()
	bool intersectionsChanged;          // +0x3c, TickIntersections() then calls UpdateIntersectionMap()
	TrainJunctionMap trainJunctions;    // +0x40
	int32_t field_0x54;
	int32_t field_0x58;
	bool occupancyChanged;              // +0x5c, set by DoMessage(); DoAnimationTick() then counts the traffic of the visible cells again
	SC4Rect<int32_t> visibleCells;      // +0x60, GetVisibleCellRect()
	cS3DVector3 viewPosition;           // +0x70, where the view was at the last HandleViewChanged() after a move, DoMessage()
	cRZRandomSuper random;              // +0x7c
	SC4ViewUtilities *view;             // +0xa44, not counted
	cISC4OccupantManager *occupantManager;     // +0xa48, counted
	cISC4OccupantFilter *networkFilter;        // +0xa4c, counted, cTrafficNetworkFilter_NetworkMap
	cISC4OccupantFilter *stoplightFilter;      // +0xa50, counted, cStoplightPropFilter
	bool isScrolling;                          // +0xa54, DoMessage()
	int32_t timingCellX;                       // +0xa58, the last cell whose signals TickIntersections() timed
	int32_t timingCellZ;                       // +0xa5c
	float roadTimer;                           // +0xa60, seconds since the lights of roads changed, TickIntersections()
	bool roadPhase;                            // +0xa64, the sides 1 and 3 are open, InitializeIntersectionEdge()
	float avenueTimer;                         // +0xa68, the same for network type 6
	bool avenuePhase;                          // +0xa6c
	UnusableRoadsMap unusableRoads;            // +0xa70, the key is x << 16 | z, HandleInsertNetworkOccupant()
	int32_t collectionCellX;                   // +0xa84, GarbageCollectPathInfo()
	int32_t collectionCellZ;                   // +0xa88
	float collectionTimer;                     // +0xa8c, DoAnimationTick(), in ms

private:
	struct CheckLayout;
};

struct cSC4TrafficNetworkMap::CheckLayout
{
	typedef char Tile[sizeof(TileInfo) == 0x58 ? 1 : -1];
	typedef char Intersection[sizeof(IntersectionArray) == 0x68 ? 1 : -1];
	typedef char Junction[sizeof(TrainJunctionArray) == 0x40 ? 1 : -1];
	typedef char AtIntersections[offsetof(cSC4TrafficNetworkMap, intersections) == 0x28 ? 1 : -1];
	typedef char AtVisibleCells[offsetof(cSC4TrafficNetworkMap, visibleCells) == 0x60 ? 1 : -1];
	typedef char AtView[offsetof(cSC4TrafficNetworkMap, view) == 0xa44 ? 1 : -1];
	typedef char AtUnusableRoads[offsetof(cSC4TrafficNetworkMap, unusableRoads) == 0xa70 ? 1 : -1];
	typedef char Size[sizeof(cSC4TrafficNetworkMap) == 0xa90 ? 1 : -1];
};

#endif
