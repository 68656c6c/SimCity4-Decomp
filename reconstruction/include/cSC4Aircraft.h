#ifndef SC4_CSC4AIRCRAFT_H
#define SC4_CSC4AIRCRAFT_H
// cSC4Aircraft (0x1ec bytes): what airplanes and helicopters have in common. SC4000/SC4Automata/source/SC4Aircraft.cpp in the Mac builds,
// which give the names of the functions.
// Order of the virtual functions: class tables 0x00A94608 (130 slots), 0x00A94580, 0x00A94564, 0x00A94500, 0x00A944EC and 0x00A944DC.
// Names of the fields are ours. They are shown by the constructor (0x004FAC60) and the functions named beside them.
#include <stddef.h>
#include "cSC4Automaton.h"
#include "SC4Percentage.h"

class cSC4Aircraft : public cSC4Automaton
{
public:
	cSC4Aircraft();   // 0x004FAC60

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004FA7A0, the class itself is 0xC96E75DC

	// cSC4Automaton
	virtual bool Init();   // 0x004FA770
	virtual bool Shutdown();   // 0x004FA790
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x004FA850
	virtual bool HandleEnterState(tAutomataState *state);   // 0x004FA7D0
	virtual bool HandleExitState(const tAutomataState *state);   // 0x004FA830
	virtual bool DoPlayerDriveTick(float elapsed);   // 0x004FB380

	virtual bool PlaceSelf();   // 0x004FAF80   slot 129

	// cSC4Occupant
	virtual bool Write(cIGZOStream &stream);   // 0x004FB060
	virtual bool Read(cIGZIStream &stream);   // 0x004FB080
	virtual uint32_t GetGZCLSID();   // 0x004FAE90

	float GetAltitude(const cS3DVector3 &position) const;   // 0x004FB0B0, height of what is below the position
	void ClipToWorld(cS3DVector3 &position) const;   // 0x004FB180

	SC4Percentage stationEfficiency;              // +0x1e4, of the police or fire station that sent it, 0x004FC440 and 0x004FAAF0
	bool isPlayerDriven;                          // +0x1e8, HandleEnterState() and HandleExitState()

private:
	struct CheckLayout;
};

struct cSC4Aircraft::CheckLayout
{
	typedef char AtEfficiency[offsetof(cSC4Aircraft, stationEfficiency) == 0x1e4 ? 1 : -1];
	typedef char AtPlayerDriven[offsetof(cSC4Aircraft, isPlayerDriven) == 0x1e8 ? 1 : -1];
	typedef char Size[sizeof(cSC4Aircraft) == 0x1ec ? 1 : -1];
};

#endif
