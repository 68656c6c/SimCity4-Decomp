#ifndef SC4_CSC4TRAFFICEFFECTMANAGER_H
#define SC4_CSC4TRAFFICEFFECTMANAGER_H
// cSC4TrafficEffectManager (0x28 bytes): accidents and other places that keep traffic away. Each cSC4TrafficAutomataManager has one, at +0xab8.
// SC4000/SC4Automata/source/SC4TrafficAutomata.cpp in the Mac builds, which give the names of both classes and of the functions.
// Names of the fields are ours. The fields are shown by the constructor of the traffic manager (0x00554360) and the functions named beside them.
#include <stddef.h>
#include <list>
#include "SC4Rect.h"
#include "cISC4Occupant.h"
#include "cRZAutoRefCount.h"
#include "cRZTimer.h"

class cIGZIStream;
class cIGZOStream;

// One such place (0x38 bytes).
class cSC4TrafficEffect
{
public:
	cSC4TrafficEffect() : x(0), z(0), radius(0), closedCells(0, 0, 0, 0), cells(0, 0, 0, 0), hasControllers(false), timeLeft(0) {}
	// The copy constructor that the compiler makes stands at 0x0054ED10. Declared here by hand, it changes the code of CreateEffect().

	int32_t x;                                    // +0x00, the city cell in the middle
	int32_t z;
	int32_t radius;                               // +0x08, in cells
	SC4Rect<int32_t> closedCells;                 // +0x0c, one cell less to each side than the next one unless radius is 0; UpdateAreas() sets both
	SC4Rect<int32_t> cells;                       // +0x1c
	cRZAutoRefCount<cISC4Occupant> occupant;      // +0x2c, Update() moves the place with it
	bool hasControllers;                          // +0x30, CreateAccident() has given automata controllers to the occupant
	uint32_t timeLeft;                            // +0x34, milliseconds; CreateEffect() starts with 0xffffffff
};

class cSC4TrafficEffectManager
{
public:
	cSC4TrafficEffectManager() : timer(4), nextUpdate(0), lastUpdate(0) {}

	void Shutdown();   // 0x00552A20
	void Update();   // 0x00552BD0, works at most twice a second
	uint32_t GetPopulateFlags(int32_t x, int32_t z);   // 0x00551630, 1: in the closed cells of an effect, 2: in its cells
	cSC4TrafficEffect *CreateAccident(cISC4Occupant *occupant, int32_t radius, uint32_t duration);   // 0x00554040
	cSC4TrafficEffect *CreateEffect(int32_t x, int32_t z, int32_t radius, cISC4Occupant *occupant);   // 0x00554160
	bool StopEffect(cSC4TrafficEffect *effect);   // 0x00552B80, always true
	bool Write(cIGZOStream &stream) const;   // 0x00552A80
	bool Read(cIGZIStream &stream);   // 0x00553E90
	bool ShutdownEffect(cSC4TrafficEffect &effect);   // 0x0054ECC0, always true
	bool UpdateAreas(cSC4TrafficEffect &effect);   // 0x0054EC60, always true

	std::list<cSC4TrafficEffect> effects;         // +0x00
	cRZTimer timer;                               // +0x08, cSC4TrafficAutomataManager::Init() starts it
	uint32_t nextUpdate;                          // +0x20, time on that timer, Update()
	uint32_t lastUpdate;                          // +0x24

private:
	struct CheckLayout;
};

struct cSC4TrafficEffectManager::CheckLayout
{
	typedef char Effect[sizeof(cSC4TrafficEffect) == 0x38 ? 1 : -1];
	typedef char AtOccupant[offsetof(cSC4TrafficEffect, occupant) == 0x2c ? 1 : -1];
	typedef char AtTimer[offsetof(cSC4TrafficEffectManager, timer) == 0x08 ? 1 : -1];
	typedef char Size[sizeof(cSC4TrafficEffectManager) == 0x28 ? 1 : -1];
};

#endif
