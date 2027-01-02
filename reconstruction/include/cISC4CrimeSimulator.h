#ifndef SC4_CISC4CRIMESIMULATOR_H
#define SC4_CISC4CRIMESIMULATOR_H
// cISC4CrimeSimulator: 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <vector>
#include "gzcom.h"

class cISC4Automaton;
class cISC4PropOccupant;
template <class T> class cISC4SimGrid;
struct cS3DVector3;

class cISC4CrimeSimulator : public cIGZUnknown
{
public:
	// One crime (0x1c bytes). Names of the fields are ours, from
	// GetCrimeIncidentArray() (0x006A1960), which fills it, and cSC4TrafficAutomataManager::PopulateCrimeLayer() (0x00553370).
	class tCrimeEvent
	{
	public:
		int32_t x;                // the cell
		int32_t z;
		uint32_t crimeType;       // +0x08
		bool visualsCreated;      // +0x0c, SetVisualsCreated()
		uint32_t field_0x10[3];   // three values from +0x1c of the incident
	};

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<uint8_t> *GetCrimeGrid() = 0;
	virtual uint32_t GetAverageCrime() = 0;
	virtual uint32_t GetMonthlyCrimeCount() = 0;
	virtual bool GetCrimeHotspot(uint8_t *unknown1, int32_t *unknown2, int32_t *unknown3) = 0;
	virtual cISC4Automaton *GetNearestCrimeSim(const cS3DVector3 &unknown1, float unknown2) = 0;
	virtual cISC4PropOccupant *GetNearestCrimeProp(const cS3DVector3 &unknown1, float unknown2) = 0;   // slot 10
	virtual bool GetCrimeIncidentArray(std::vector<tCrimeEvent> &vector) = 0;
	virtual bool SetVisualsCreated(uint32_t unknown1, bool unknown2) = 0;
	virtual bool GetVisualsCreated(uint32_t unknown1) = 0;
};

#endif
