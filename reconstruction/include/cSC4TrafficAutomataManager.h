#ifndef SC4_CSC4TRAFFICAUTOMATAMANAGER_H
#define SC4_CSC4TRAFFICAUTOMATAMANAGER_H
// cSC4TrafficAutomataManager (0xae0 bytes): puts automata on the network according to the traffic that is simulated there, and sends out those
// that are called to a place. The managers of the vehicles and the pedestrians derive from it.
// SC4000/SC4Automata/source/SC4TrafficAutomata.cpp in the Mac builds, which give the names of the functions and of the two nested types.
// Order of the virtual functions: class tables 0x00A9BD88 (92 slots), 0x00A9BD78, 0x00A9BD60 and 0x00A9BD50.
// Names of the fields are ours. They are shown by the constructor (0x00554360), Write() and Read(), and the functions named beside them.
//
// A layer is a kind of traffic, cISC4AutomataManager::PopulateLayer in the Mac builds: 1 what the manager itself stands for (cars or pedestrians, by
// its default group, path type and travel type), 2 bus, 3 freight truck, 4 train, 5 freight train, 6 subway, 7 trips from an occupant, 8 crime,
// 9 elevated train, 10 monorail. The travel types in GetEdgeDensity() and the groups in GetAutomataGroupForLayer() show them. GetEdgeDensity() calls
// GetOccupantTripEdgeDensity() for 7 and 8; PopulateVisibleArea() calls PopulateCrimeLayer() for 8 (0x005521A4).
// A path type is cISC4PathInfo::tPathType there.
#include <stddef.h>
#include <list>
#include <vector>
#include "cISC4TrafficNetworkMap.h"
#include "cSC4AutomataManager.h"
#include "cSC4TrafficEffectManager.h"

class cISC4TrafficSimulator;
class cSC4ResponseCurve;
class cSC4TrafficAutomaton;

class cSC4TrafficAutomataManager : public cSC4AutomataManager
{
public:
	// A layer that this manager puts on the network, and how long ago it did that.
	struct LayerUpdate
	{
		int32_t layer;
		float elapsed;                            // PopulateVisibleArea() adds the time of a tick and sets it to 0 when the layer is done
	};
	// Automata that were called to an occupant and are not sent yet (0x1c bytes), DispatchResponseAutomata() and UpdateResponseList().
	struct tResponseAutomataInfo
	{
		uint32_t group;
		cISC4Occupant *occupant;                  // +0x04, holds a reference
		uint32_t count;                           // +0x08
		bool isLocal;                             // +0x0c, they start on a network piece beside the occupant, SpawnOccupantAutomaton()
		uint8_t distance;                         // +0x0d, how far from the occupant they start, or their cell lifespan if isLocal
		uint32_t flags;                           // +0x10
		float delay;                              // +0x14, until the next attempt
		uint32_t attempts;                        // +0x18, given up after the sixth
	};

	cSC4TrafficAutomataManager();   // 0x00554360

	// cISC4AutomataManager
	virtual bool Init();   // 0x0054DBA0
	virtual bool Shutdown();   // 0x00552D00
	virtual bool RemoveAutomaton(cISC4Automaton *automaton, bool now);   // 0x0054D690
	virtual bool GetRandomCreationPoint(uint32_t group, const cS3DVector3 &center, float minRadius, float maxRadius, cS3DVector3 &point, uint32_t flags, cS3DVector3 *direction);   // 0x00553080
	virtual cISC4Automaton *Dispatch(uint32_t group, const tDispatchLocation &from, const tDispatchLocation &to, uint32_t flags, uint8_t minLength, const cGZPersistResourceKey &modelKey, uint8_t priority);   // 0x0054DBF0
	virtual cISC4Automaton *Dispatch(cISC4Automaton *automaton, const tDispatchLocation &from, const tDispatchLocation &to, uint32_t flags, uint8_t minLength);   // 0x00551730

	// cSC4AutomataManager
	virtual ~cSC4TrafficAutomataManager();   // 0x00553860
	virtual bool IsAutomatonOnscreen(cISC4Automaton *automaton);   // 0x0054DFB0
	virtual bool HandleRemoveNetworkOccupant(cISC4NetworkOccupant *occupant);   // 0x0054ED90
	virtual bool HandleNewBuilding(cISC4BuildingOccupant *building);   // 0x0054D250
	virtual bool HandleRemoveOccupant(cISC4Occupant *occupant);   // 0x005516C0
	virtual void HandlePostCityInit();   // 0x0054F7B0
	virtual void DoAnimationTick(uint32_t time, float elapsed);   // 0x00553300
	virtual void ScanExemplars();   // 0x0054D780

	virtual int32_t GetDefaultPathType(cSC4TrafficAutomaton *automaton) const;   // 0x0054D6C0   slot 68
	virtual void RecalculateLeaders(cSC4TrafficAutomaton *automaton);   // 0x0054FBC0
	virtual bool DispatchResponseAutomata(uint32_t group, cISC4Occupant *occupant, uint32_t count, bool isLocal, uint8_t distance, uint32_t flags);   // 0x005538D0   slot 70
	virtual cSC4TrafficAutomaton *SpawnOccupantAutomaton(cISC4NetworkOccupant *occupant, int32_t cellLifespan, uint32_t group, uint32_t flags, bool useLayer, int32_t pathType);   // 0x0054F8A0
	virtual void GetEdgeDensity(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t layer, float multiplier, float (*density)[4]);   // 0x0054DDB0
	virtual int32_t GetPathTypeForLayer(int32_t layer) const;   // 0x0054D3C0
	virtual uint32_t GetAutomataGroupForLayer(int32_t layer) const;   // 0x0054D420
	virtual float GetEdgeDensityMultiplier(int32_t layer);   // 0x0054DF40
	virtual void PopulateVisibleArea(float elapsed);   // 0x00552000
	// Two overloads: cl gives them their slots in the reverse order.
	virtual void PopulateNetworkOccupant(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t layer, int32_t x, int32_t z, float clockMultiplier, double densityMultiplier);   // 0x00551A50   slot 78
	virtual void PopulateNetworkOccupant(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t x, int32_t z, float elapsed);   // 0x005554E0   slot 77
	virtual bool MaybeSpawnAutomaton(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t layer, float elapsed, uint8_t entryEdge, uint8_t exitEdge, double autosPerSecond, float density);   // 0x0054EF00
	virtual void SpawnAutomaton(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t layer, uint8_t entryEdge, uint8_t exitEdge, float density);   // 0x0054F3C0   slot 80
	virtual void RecallAutomatonFromNetwork(cISC4TrafficNetworkMap::TileInfo *tile, int32_t pathType);   // 0x005539A0
	virtual bool IsOffscreenEntryEdge(cISC4TrafficNetworkMap::TileInfo *tile, int32_t x, int32_t z, uint8_t edge);   // 0x0054D260
	virtual bool PopulateCrimeLayer(float multiplier);   // 0x00553370
	virtual bool UpdateResponseList(float elapsed);   // 0x00552DE0
	virtual const cSC4ResponseCurve &GetEdgeDensityCurve(int32_t layer);   // 0x0054D560, gives an address: reference or pointer is not known
	virtual float GetMaxAutosPerSecond(int32_t layer);   // 0x0054D5C0
	virtual float GetCommotionMultiplier(cISC4NetworkOccupant *occupant, int32_t layer);   // 0x0054D630
	virtual void GetOccupantTripEdgeDensity(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, float multiplier, float (*density)[4]);   // 0x0054D4A0
	virtual bool PopulateNetworkOccupantForCrimeLayer(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, float multiplier, uint32_t crimeCount, uint32_t crimeType);   // 0x0054FA10
	virtual bool GetDispatchDestinationPoint(cSC4TrafficAutomaton *automaton, cS3DVector3 &position);   // 0x00552450   slot 90
	virtual int32_t ChooseNetworkTypeForPathType(cISC4NetworkOccupant *occupant, int32_t pathType);   // 0x0054D300

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x00553570, const in the Mac builds
	virtual bool Read(cIGZIStream &stream);   // 0x00554410

	bool IsTrafficAutomaton(cISC4Automaton *automaton) const;   // 0x0054D150
	bool IsTrainGroup(uint32_t group) const;   // 0x0054D1A0, name not certain
	bool IsElevatedTrainGroup(uint32_t group) const;   // 0x0054D210, our name
	bool IsMonorailGroup(uint32_t group) const;   // 0x0054D230, our name
	static bool IsLayerVisible(int32_t layer);   // 0x0054DD00
	void ChooseRandomModel(uint32_t group, cISC4NetworkOccupant *occupant, int32_t layer, cGZPersistResourceKey &key);   // 0x0054DD50, name not certain

	cISC4TrafficSimulator *trafficSimulator;      // +0xa88, Init()
	int32_t defaultPathType;                      // +0xa8c, GetDefaultPathType()
	int32_t defaultTravelType;                    // +0xa90, the travel type of layer 1, GetEdgeDensity()
	std::list<LayerUpdate> layers;                // +0xa94
	std::list<LayerUpdate>::iterator currentLayer;   // +0xa98, PopulateVisibleArea()
	int32_t nextCellX;                            // +0xa9c, where PopulateVisibleArea() goes on; -1: with the next layer
	int32_t nextCellZ;                            // +0xaa0
	float crimeDensity;                           // +0xaa4, PopulateNetworkOccupantForCrimeLayer()
	std::vector<tResponseAutomataInfo> responseAutomata;   // +0xaa8
	cSC4TrafficEffectManager effectManager;       // +0xab8

private:
	struct CheckLayout;
};

struct cSC4TrafficAutomataManager::CheckLayout
{
	typedef char Response[sizeof(tResponseAutomataInfo) == 0x1c ? 1 : -1];
	typedef char AtSimulator[offsetof(cSC4TrafficAutomataManager, trafficSimulator) == 0xa88 ? 1 : -1];
	typedef char AtLayers[offsetof(cSC4TrafficAutomataManager, layers) == 0xa94 ? 1 : -1];
	typedef char AtResponse[offsetof(cSC4TrafficAutomataManager, responseAutomata) == 0xaa8 ? 1 : -1];
	typedef char AtEffects[offsetof(cSC4TrafficAutomataManager, effectManager) == 0xab8 ? 1 : -1];
	typedef char Size[sizeof(cSC4TrafficAutomataManager) == 0xae0 ? 1 : -1];
};

#endif
