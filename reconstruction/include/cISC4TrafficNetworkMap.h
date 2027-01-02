#ifndef SC4_CISC4TRAFFICNETWORKMAP_H
#define SC4_CISC4TRAFFICNETWORKMAP_H
// cISC4TrafficNetworkMap (IID 0xCA0F81B9): 45 slots. The network tiles of the city: which occupant lies on a cell, and what drives there.
// Names, order and arguments: Mac class tables (work/gx/classtables) for cSC4TrafficNetworkMap, vtable 0x00A8FED8, and names/mac64_pairs.tsv;
// the results are those of the functions in the vtable. Slots 7, 8, 10 and 11 have no Mac name of their own: they return an occupant like
// slot 9, and cl puts overloads next to each other, so they are taken for overloads of it.
// cl gives overloads their slots in the reverse order of their declarations.
#include <hash_map>
#include <list>
#include <vector>
#include "gzcom.h"
#include "SC4Rect.h"

class cISC4NetworkOccupant;
class cISC4Occupant;
class cISC4PropOccupant;
class cSC4TrafficAutomaton;
struct cS3DVector3;

class cISC4TrafficNetworkMap : public cIGZUnknown
{
public:
	// Traffic on one path of a tile, for one populate layer. This name and FrequencyEntry are those of the Mac build, which has a vector of vectors
	// of LaneTickEntry. FrequencyEntry is likely: it is the other record that is kept in a vector. The names of the members are ours, after the
	// functions that return them.
	struct LaneTickEntry
	{
		uint32_t pathKey;         // explained in cISC4PathInfo.h
		float laneTick;           // +0x04, GetLaneTick(); Read() (0x004B4DE0) and Write() (0x004B1CE0) use the stream functions for float
		float autosPerSecond;     // +0x08, GetAutosPerSecond() for a layer
		uint16_t automataCount;   // +0x0c, GetAutomataCount() for a layer
		LaneTickEntry(uint32_t newPathKey, float newLaneTick) : pathKey(newPathKey), laneTick(newLaneTick), autosPerSecond(0.0f), automataCount(0) {}
		bool operator==(const LaneTickEntry &other) const { return pathKey == other.pathKey; }   // in the search 0x004AE460
	};
	// Traffic of one path type on a tile, all layers together.
	struct FrequencyEntry
	{
		int32_t pathType;
		float autosPerSecond;     // +0x04, GetAutosPerSecond() for a path type
		uint16_t automataCount;   // +0x08, GetAutomataCount() for a path type
		FrequencyEntry(int32_t newPathType) : pathType(newPathType), autosPerSecond(0), automataCount(0) {}
	};
	// One network on a cell, 0x58 bytes. Members: 0x004B4120, 0x004AFCE0, 0x004AFE50, 0x004B4BF0 and 0x004B2970; their names are ours.
	struct TileInfo
	{
		cISC4NetworkOccupant *occupant;
		std::vector<std::vector<LaneTickEntry> > layers;   // +0x04, one for each populate layer, layer 1 is the first
		std::vector<FrequencyEntry> pathTypes;             // +0x10
		std::list<cSC4TrafficAutomaton *> automata;        // +0x1c, what drives on this network here, EnterNetwork() (0x004B1C00)
		uint32_t zoneMask;                                 // +0x20, of the buildings beside the road: 1 residential, 2 commercial, 4 industrial, CheckCellOccupancy() (0x004AEC70)
		uint32_t wealthMask;                               // +0x24, bit 0 for wealth 1
		uint32_t purposeMask;                              // +0x28, bit 0 for purpose 1
		uint16_t traffic[4];                               // +0x2c, one for each side
		uint16_t turns[4][4];                              // +0x34, from side, to side
		TileInfo *next;                                    // +0x54, the next network on the same cell

		void *operator new(size_t);      // these two are defined in cSC4TrafficNetworkMap.h
		void operator delete(void *block);
	};
	// The signal on one side of an intersection, 0x14 bytes. Mac name; the names of the members are ours: InitializeIntersectionEdge() (0x004AE9E0) and
	// TickSingleIntersection() (0x004AFB80).
	struct IntersectionInfo
	{
		int32_t type;       // 0 none, 2 traffic light, 3 railway crossing; 1 on a side that joins a network of type 3
		bool isOpen;        // +0x04, a green light, or no train at the crossing
		bool isChanging;    // +0x05, less than 0.75 is left
		float openTime;     // +0x08, the times are in seconds
		float closedTime;   // +0x0c
		float timeLeft;     // +0x10
	};
	// An intersection, 0x68 bytes. Mac name; the names of the members are ours.
	struct IntersectionArray
	{
		IntersectionInfo sides[4];
		bool field_0x50;                                // cleared by InitializeIntersection() (0x004AFC20)
		std::vector<cISC4PropOccupant *> props;         // +0x54, traffic lights and crossing gates, InitIntersectionProps() (0x004B2640)
		std::list<cSC4TrafficAutomaton *> trains;       // +0x60, MarkTrainInCell() (0x004B19F0)
		bool needsPropUpdate;                           // +0x64, UpdateIntersectionProps() (0x004AE850) clears it
	};
	// The ways through a railway junction from one side. The name is ours.
	struct TrainJunctionSide
	{
		std::vector<uint32_t> pathKeys;
		uint16_t current;   // +0x0c, GetTrainJunctionPath(), index of the path that trains take
	};
	// A railway junction, 0x40 bytes. Mac name; the name of the member is ours.
	struct TrainJunctionArray
	{
		TrainJunctionSide sides[4];
	};
	// Mac name
	struct hash_cISC4NetworkOccupant
	{
		size_t operator()(cISC4NetworkOccupant *occupant) const { return reinterpret_cast<size_t>(occupant); }
	};
	typedef std::hash_map<cISC4NetworkOccupant *, IntersectionArray, hash_cISC4NetworkOccupant> IntersectionMap;   // our name for the type

	virtual bool Init() = 0;                            // slot 3
	virtual bool Shutdown() = 0;                        // slot 4
	virtual bool HandleTuningParametersChanged() = 0;   // slot 5
	virtual uint8_t ChooseWeightedEdge(const float *edgeWeights, uint8_t *edgeOrder) = 0;   // slot 6
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z) const = 0;   // slot 11
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z, float lowest, float highest) const = 0;   // slot 10
	virtual cISC4NetworkOccupant *FindNetworkOccupant(const float *position) const = 0;   // slot 9
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z, uint32_t networkFlags, bool searchAll) const = 0;   // slot 8
	virtual cISC4NetworkOccupant *FindNetworkOccupant(const float *position, uint32_t networkFlags, bool searchAll) const = 0;   // slot 7
	virtual TileInfo *FindNetworkTile(int32_t x, int32_t z, float lowest, float highest) const = 0;   // slot 12
	virtual TileInfo *GetTileInfoAtCell(int32_t x, int32_t z) const = 0;       // slot 13
	virtual TileInfo *SafeGetTileInfoAtCell(int32_t x, int32_t z) const = 0;   // slot 14
	virtual TileInfo *GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *occupant, uint8_t edge, bool onlyConnected, int32_t pathType) const = 0;   // slot 15
	virtual TileInfo *GetTileInfoByNetwork(cISC4NetworkOccupant *occupant) const = 0;   // slot 16
	virtual const SC4Rect<int32_t> &GetVisibleCellRect() const = 0;   // slot 17
	virtual float GetRoadAltitude(float x, float z) const = 0;        // slot 18
	virtual float *GetLaneTick(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) = 0;   // slot 19
	virtual float *GetAutosPerSecond(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) = 0;   // slot 21
	virtual float *GetAutosPerSecond(cISC4NetworkOccupant *occupant, int32_t pathType) = 0;   // slot 20
	virtual uint16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) = 0;   // slot 24
	virtual uint16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, uint32_t pathKey) = 0;   // slot 23
	virtual uint16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t pathType) = 0;   // slot 22
	// The roads at most searchDistance cells away, without those nearer than excludedDistance cells when that is not 0 (0x004B2A20).
	virtual bool GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, cISC4Occupant *occupant, int32_t searchDistance, int32_t excludedDistance, uint32_t networkFlags) = 0;   // slot 26
	virtual bool GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, const SC4Rect<int32_t> &cells, int32_t searchDistance, int32_t excludedDistance, uint32_t networkFlags) = 0;   // slot 25
	virtual uint16_t GetAutomataCountForLane(cISC4NetworkOccupant *occupant, uint32_t pathKey) = 0;   // slot 27
	virtual bool ConnectionExists(int32_t x, int32_t z, uint8_t entryEdge, uint8_t exitEdge, int32_t pathType) const = 0;   // slot 29
	virtual bool ConnectionExists(cISC4NetworkOccupant *occupant, uint8_t entryEdge, uint8_t exitEdge, int32_t pathType) const = 0;   // slot 28
	virtual bool EnterNetwork(cSC4TrafficAutomaton *automaton, cISC4NetworkOccupant *occupant) = 0;   // slot 30
	virtual bool ExitNetwork(cSC4TrafficAutomaton *automaton, cISC4NetworkOccupant *occupant, uint32_t pathKey) = 0;   // slot 31
	virtual void TickIntersections(float elapsed) = 0;   // slot 32
	virtual int32_t CheckIntersection(cISC4NetworkOccupant *occupant, cSC4TrafficAutomaton *automaton, uint32_t pathKey, float &timeInState) = 0;   // slot 33, result 0: the way is free, else the type of the closed signal; the time is FLT_MAX without a traffic light
	virtual bool IsIntersection(cISC4NetworkOccupant *occupant) = 0;       // slot 34
	virtual IntersectionMap &GetIntersectionMap() = 0;                     // slot 35
	virtual void UpdateIntersection(cISC4NetworkOccupant *occupant) = 0;   // slot 36
	virtual void SwitchStoplightStates(cISC4PropOccupant *stoplight) = 0;  // slot 37
	virtual void MarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z) = 0;     // slot 38
	virtual void UnmarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z) = 0;   // slot 39
	virtual uint32_t GetTrainJunctionPath(cISC4NetworkOccupant *occupant, uint8_t edge) const = 0;   // slot 40
	virtual int32_t GetTrainJunctionKeys(cISC4NetworkOccupant *occupant, uint8_t edge, std::vector<uint32_t> &keys, uint16_t &current) const = 0;   // slot 41
	virtual bool ToggleTrainJunction(cISC4NetworkOccupant *occupant) = 0;   // slot 42
	virtual bool ConstrainPointToNetworkTile(cS3DVector3 &position, uint32_t networkFlags) const = 0;   // slot 43
	virtual bool ConstrainVectorToNetworkTile(const cS3DVector3 &from, cS3DVector3 &to, uint32_t networkFlags) const = 0;   // slot 44
};

#endif
