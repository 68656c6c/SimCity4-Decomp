#ifndef SC4_CSC4TRAFFICAUTOMATON_H
#define SC4_CSC4TRAFFICAUTOMATON_H
// cSC4TrafficAutomaton (0x254 bytes, IID 0x8B99EE7C): an automaton that follows the paths of the network: vehicles, trains and pedestrians.
// SC4000/SC4Automata/source/SC4TrafficAutomata.cpp in the Mac builds, which give the names of the functions and of tLookaheadNode.
// Order of the virtual functions: class tables 0x00A9C068 (176 slots), 0x00A9BFE0, 0x00A9BFC4, 0x00A9BF60, 0x00A9BF4C and 0x00A9BF3C.
// Names of the fields are ours. They are shown by the constructor (0x005544D0), Write() and Read(), and the functions named beside them.
#include <stddef.h>
#include <deque>
#include <vector>
#include "SC4Rect.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4PathInfo.h"
#include "cISC4TrafficNetworkMap.h"
#include "cRZAutoRefCount.h"
#include "cSC4Automaton.h"

class cISC4Lot;
class cISC4NeighborConnection;
class cSC4TrafficAutomataManager;

class cSC4TrafficAutomaton : public cSC4Automaton
{
public:
	// One network piece in front of the automaton. A path key is explained in cISC4PathInfo.h.
	struct tLookaheadNode
	{
		cRZAutoRefCount<cISC4NetworkOccupant> occupant;
		uint32_t pathKey;
		bool isLast;              // +0x08, no piece follows this one, ChooseLookaheadTiles()
	};
	// One network piece that the automaton has passed, cSC4Vehicle::GetPathHistory().
	struct tPathNode
	{
		cRZAutoRefCount<cISC4NetworkOccupant> occupant;
		uint32_t pathKey;
	};
	// One cell of a route. The Mac build has it as cISC4PathFinder::RouteData.
	struct tRouteStep
	{
		uint8_t x;
		uint8_t z;
		uint8_t field_0x02;       // read and written only
	};

	cSC4TrafficAutomaton(cSC4TrafficAutomataManager *manager, cGZPersistResourceKey key);   // 0x005544D0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0054D7F0
	virtual bool Init();   // 0x0054D790
	virtual bool Shutdown();   // 0x00555310
	virtual void SetDestination(const cS3DVector3 &destination);   // 0x0054E5B0
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x0054E050
	virtual cRZString &GetDebugExtraText() const;   // 0x00553CF0
	virtual bool DoStateTick(float elapsed);   // 0x00550090
	virtual bool HandleEnterState(tAutomataState *state);   // 0x005546E0
	virtual bool HandleExitState(const tAutomataState *state);   // 0x005535D0

	virtual bool DoPathTick(float elapsed);   // 0x0054FDC0   slot 129
	virtual bool DoStraightLineTick(float elapsed);   // 0x00550190
	virtual bool StartTrip(cISC4NetworkOccupant *occupant, uint32_t pathKey, bool keepPosition);   // 0x0054E920
	virtual void SetPath(cISC4NetworkOccupant *occupant, uint32_t pathKey, const cISC4PathInfo::tPathPoints *path, bool keepPosition);   // 0x00550760
	virtual bool InterpolateAlongPath(float distance, const cS3DVector3 &start, cS3DVector3 &position, int32_t *pointIndex, const cISC4PathInfo::tPathPoints *path, float *remaining);   // 0x005504E0
	virtual bool SnapToPath();   // 0x00550B60
	virtual void HandleNetworkOccupantRemoved();   // 0x0054D820
	virtual uint32_t GetPathKey() const;   // 0x00504F70
	virtual cISC4NetworkOccupant *GetNetworkOccupant() const;   // 0x00505100
	virtual float GetPathOffset() const;   // 0x00504F80
	virtual void SetPathOffset(float offset);   // 0x00623B80
	virtual const cS3DVector3 &GetPathPos() const;   // 0x00546020   slot 140, gives the position
	virtual bool IsTrain() const;   // 0x00648EF0
	virtual bool BeginRoute(bool resume);   // 0x00554AB0
	virtual const cS3DVector3 &GetDispatchDestination() const;   // 0x00520080, gives the destination
	virtual const std::deque<tRouteStep> &GetRouteInfo() const;   // 0x00504F90
	virtual bool SetRouteInfo(const std::deque<tRouteStep> &newRoute, bool begin, bool resume);   // 0x005559D0
	virtual bool CloseEnoughToDispatchDestination() const;   // 0x0054DAB0
	virtual void RemoveSurroundingAutomata(cISC4NetworkOccupant *occupant, int32_t depth);   // 0x00551480
	virtual cSC4TrafficAutomaton *FindLeader();   // 0x00551C20
	virtual void SetDetectCollisions(bool value);   // 0x0054EB20
	virtual bool GetDetectCollisions() const;   // 0x00504FA0   slot 150
	virtual float GetSafeDistance();   // 0x00551300
	virtual bool GetStopPoint(cS3DVector3 &point);   // 0x0054EB90
	virtual uint8_t GetCellLifespan() const;   // 0x00504FB0
	virtual void SetCellLifespan(uint8_t value);   // 0x00504FC0
	virtual void UpdateOrientation(const cS3DVector3 &newPosition, float *newDirection);   // 0x0054EA80, three floats
	virtual const std::deque<tLookaheadNode> &GetLookaheadDeque() const;   // 0x00504FD0
	virtual void OffsetPathPoint(cS3DVector3 &point);   // 0x005510D0
	virtual void RecalculatePathOffset();   // 0x0053CC00
	virtual void SlowDownForStopLight();   // 0x0054DA00
	virtual void ReturnToDefaultSpeed();   // 0x0054DA50   slot 160
	virtual void UpdateCollision();   // 0x0054E1A0
	virtual bool CheckIntersectionDensity();   // 0x0054E410
	virtual bool DoStopSignTick(float elapsed);   // 0x005500D0
	virtual bool DoStopAtStationTick(float elapsed);   // 0x0054E3D0
	virtual bool ChooseNewDestination();   // 0x00553AA0
	virtual bool ChooseLookaheadTiles();   // 0x00554870
	virtual bool ChooseLookaheadTileByDensity(const tLookaheadNode &current, tLookaheadNode &next);   // 0x00550F40
	virtual bool ChooseLookaheadTileByRoute(const tLookaheadNode &current, tLookaheadNode &next);   // 0x005527E0
	virtual bool ChooseBestPath(std::deque<tLookaheadNode>::iterator node, const cS3DVector3 &point, uint32_t &bestKey, float &bestDistance);   // 0x00552520
	virtual bool ApplyAttractionWeight(cISC4NetworkOccupant *occupant, float (*weights)[4]);   // 0x0054E790   slot 170
	virtual int32_t GetEdgeFromVector(cISC4NetworkOccupant *occupant, const cS3DVector3 &vector, uint8_t &edge, bool onlyConnected);   // 0x0054D8D0, 0 or 1 in eax
	virtual bool HandleExitNetwork(cISC4NetworkOccupant *occupant, uint32_t pathKey, cISC4Lot *lot, const SC4Rect<int32_t> &cells);   // 0x0054D830
	virtual bool ChooseRandomPath(cISC4NetworkOccupant *occupant, uint32_t pathKey);   // 0x0054D860
	virtual cSC4TrafficAutomataManager *GetTrafficAutomataManager();   // __purecall in the class table; pedestrians 0x00544D90, vehicles 0x0055BF60
	virtual uint32_t GetDesiredLookaheadCount() const;   // 0x00504FE0   slot 175

	// cSC4Occupant
	virtual bool Write(cIGZOStream &stream);   // 0x00551DE0
	virtual bool Read(cIGZIStream &stream);   // 0x00554D20

	virtual ~cSC4TrafficAutomaton();   // 0x00504E30

	void SetPopulateLayer(int32_t layer);   // 0x0054E690, the enum cISC4AutomataManager::PopulateLayer in the Mac build
	int32_t GetPopulateLayer() const { return populateLayer; }   // name is ours; 0x0054E410 and 0x00552450 match only with a call here
	uint8_t ChooseExitEdge(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, uint8_t entryEdge, uint8_t *edges);   // 0x0054E6F0, the result of ChooseWeightedEdge()
	bool ShouldKeepAlive() const;   // 0x0054EA30
	cSC4TrafficAutomaton *FindLeaderInTile(cISC4NetworkOccupant *occupant, uint32_t key, uint32_t exitMask, uint32_t entryMask);   // 0x0054FC30, the nearest one with the flag 0x2000 or with a path key that is equal under one of the masks
	void ClearLookaheadDeque();   // 0x00554640
	cISC4NeighborConnection *FindBestNeighborConnection();   // 0x00554EA0

	int32_t populateLayer;                        // +0x1e4, SetPopulateLayer(); starts as 7
	uint8_t cellLifespan;                         // +0x1e8, GetCellLifespan(); network pieces until it goes away
	cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;   // +0x1ec, GetNetworkOccupant()
	cRZAutoRefCount<cISC4PathInfo> pathInfo;      // +0x1f0, of that piece, SetPath()
	uint32_t pathKey;                             // +0x1f4, GetPathKey()
	const cISC4PathInfo::tPathPoints *path;       // +0x1f8, points of that path, SetPath()
	int32_t pathPointIndex;                       // +0x1fc, InterpolateAlongPath(); the last point that was passed
	float pathOffset;                             // +0x200, GetPathOffset(); to the side
	std::deque<tLookaheadNode> lookahead;         // +0x204, GetLookaheadDeque(); the first one is the piece it is on
	std::deque<tRouteStep> route;                 // +0x22c, GetRouteInfo()

private:
	struct CheckLayout;
};

struct cSC4TrafficAutomaton::CheckLayout
{
	typedef char Node[sizeof(tLookaheadNode) == 0xc ? 1 : -1];
	typedef char Step[sizeof(tRouteStep) == 3 ? 1 : -1];
	typedef char AtLayer[offsetof(cSC4TrafficAutomaton, populateLayer) == 0x1e4 ? 1 : -1];
	typedef char AtPathKey[offsetof(cSC4TrafficAutomaton, pathKey) == 0x1f4 ? 1 : -1];
	typedef char AtLookahead[offsetof(cSC4TrafficAutomaton, lookahead) == 0x204 ? 1 : -1];
	typedef char AtRoute[offsetof(cSC4TrafficAutomaton, route) == 0x22c ? 1 : -1];
	typedef char Size[sizeof(cSC4TrafficAutomaton) == 0x254 ? 1 : -1];
};

#endif
