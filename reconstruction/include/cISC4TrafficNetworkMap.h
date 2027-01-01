#ifndef SC4_CISC4TRAFFICNETWORKMAP_H
#define SC4_CISC4TRAFFICNETWORKMAP_H
// cISC4TrafficNetworkMap (IID 0xCA0F81B9): 45 slots. The network tiles of the city: which occupant lies on a cell, and what drives there.
// Names, order and arguments: Mac class tables (work/gx/classtables) for cSC4TrafficNetworkMap, vtable 0x00A8FED8, and names/mac64_pairs.tsv;
// the results are those of the functions in the vtable. Slots 7, 8, 10 and 11 have no Mac name of their own: they return an occupant like
// slot 9, and cl puts overloads next to each other, so they are taken for overloads of it.
// cl gives overloads their slots in the reverse order of their declarations.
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
	// One network on a cell, 0x58 bytes. Members: 0x004B4120, 0x004AFCE0 and 0x004AFE50; their names are ours. The padding holds
	// two containers: a vector of vectors at +0x04 and a vector at +0x10 (0x004B4120).
	struct TileInfo
	{
		cISC4NetworkOccupant *occupant;
		char pad_0x04[0x1c - 0x04];
		std::list<cSC4TrafficAutomaton *> automata;   // +0x1c, what drives on this network here, EnterNetwork() (0x004B1C00)
		uint32_t networkMask;     // +0x20
		uint32_t rotationMask;    // +0x24
		uint32_t typeMask;        // +0x28
		uint16_t traffic[4];      // +0x2c, one for each side
		uint16_t turns[4][4];     // +0x34, from side, to side
		TileInfo *next;   // +0x54, the next network on the same cell
	};

	virtual bool Init() = 0;                            // slot 3
	virtual bool Shutdown() = 0;                        // slot 4
	virtual bool HandleTuningParametersChanged() = 0;   // slot 5
	virtual uint8_t ChooseWeightedEdge(const float *weights, uint8_t *edges) = 0;   // slot 6
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z) const = 0;   // slot 11
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z, float lowest, float highest) const = 0;   // slot 10
	virtual cISC4NetworkOccupant *FindNetworkOccupant(const float *position) const = 0;   // slot 9
	virtual cISC4NetworkOccupant *FindNetworkOccupant(int32_t x, int32_t z, uint32_t networkFlags, bool searchAll) const = 0;   // slot 8
	virtual cISC4NetworkOccupant *FindNetworkOccupant(const float *position, uint32_t networkFlags, bool searchAll) const = 0;   // slot 7
	virtual TileInfo *FindNetworkTile(int32_t x, int32_t z, float lowest, float highest) const = 0;   // slot 12
	virtual TileInfo *GetTileInfoAtCell(int32_t x, int32_t z) const = 0;       // slot 13
	virtual TileInfo *SafeGetTileInfoAtCell(int32_t x, int32_t z) const = 0;   // slot 14
	virtual TileInfo *GetTileInfoAtNeighborEdge(cISC4NetworkOccupant *occupant, uint8_t edge, bool unknown3, int32_t pathType) const = 0;   // slot 15
	virtual TileInfo *GetTileInfoByNetwork(cISC4NetworkOccupant *occupant) const = 0;   // slot 16
	virtual const SC4Rect<int32_t> &GetVisibleCellRect() const = 0;   // slot 17
	virtual float GetRoadAltitude(float x, float z) const = 0;        // slot 18
	virtual int32_t *GetLaneTick(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) = 0;   // slot 19
	virtual float *GetAutosPerSecond(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) = 0;   // slot 21
	virtual float *GetAutosPerSecond(cISC4NetworkOccupant *occupant, int32_t pathType) = 0;   // slot 20
	virtual int16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, int32_t pathType, uint8_t entryEdge, uint8_t exitEdge) = 0;   // slot 24
	virtual int16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t populateLayer, uint32_t pathKey) = 0;   // slot 23
	virtual int16_t *GetAutomataCount(cISC4NetworkOccupant *occupant, int32_t pathType) = 0;   // slot 22
	virtual bool GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, cISC4Occupant *occupant, int32_t unknown3, int32_t unknown4, uint32_t networkFlags) = 0;   // slot 26
	virtual bool GetSurroundingRoads(std::vector<cISC4NetworkOccupant *> &roads, const SC4Rect<int32_t> &cells, int32_t unknown3, int32_t unknown4, uint32_t networkFlags) = 0;   // slot 25
	virtual uint16_t GetAutomataCountForLane(cISC4NetworkOccupant *occupant, uint32_t pathKey) = 0;   // slot 27
	virtual bool ConnectionExists(int32_t x, int32_t z, uint8_t entryEdge, uint8_t exitEdge, int32_t pathType) const = 0;   // slot 29
	virtual bool ConnectionExists(cISC4NetworkOccupant *occupant, uint8_t entryEdge, uint8_t exitEdge, int32_t pathType) const = 0;   // slot 28
	virtual bool EnterNetwork(cSC4TrafficAutomaton *automaton, cISC4NetworkOccupant *occupant) = 0;   // slot 30
	virtual bool ExitNetwork(cSC4TrafficAutomaton *automaton, cISC4NetworkOccupant *occupant, uint32_t pathKey) = 0;   // slot 31
	virtual void TickIntersections(float time) = 0;   // slot 32
	virtual int32_t CheckIntersection(cISC4NetworkOccupant *occupant, cSC4TrafficAutomaton *automaton, uint32_t pathKey, float &distance) = 0;   // slot 33, result 0: the way is free
	virtual bool IsIntersection(cISC4NetworkOccupant *occupant) = 0;       // slot 34
	virtual void *GetIntersectionMap() = 0;                                // slot 35, the type of the map is not known
	virtual void UpdateIntersection(cISC4NetworkOccupant *occupant) = 0;   // slot 36
	virtual void SwitchStoplightStates(cISC4PropOccupant *stoplight) = 0;  // slot 37
	virtual void MarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z) = 0;     // slot 38
	virtual void UnmarkTrainInCell(cSC4TrafficAutomaton *train, int32_t x, int32_t z) = 0;   // slot 39
	virtual uint32_t GetTrainJunctionPath(cISC4NetworkOccupant *occupant, uint8_t edge) const = 0;   // slot 40
	virtual int32_t GetTrainJunctionKeys(cISC4NetworkOccupant *occupant, uint8_t edge, std::vector<uint32_t> &keys, uint16_t &unknown4) const = 0;   // slot 41
	virtual bool ToggleTrainJunction(cISC4NetworkOccupant *occupant) = 0;   // slot 42
	virtual bool ConstrainPointToNetworkTile(cS3DVector3 &position, uint32_t networkFlags) const = 0;   // slot 43
	virtual bool ConstrainVectorToNetworkTile(const cS3DVector3 &from, cS3DVector3 &to, uint32_t networkFlags) const = 0;   // slot 44
};

#endif
