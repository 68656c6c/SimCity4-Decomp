#ifndef SC4_CISC4FLORASIMULATOR_H
#define SC4_CISC4FLORASIMULATOR_H
// cISC4FloraSimulator: 25 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <hash_set>
#include <vector>
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistDBSegment;
class cISC4FloraTypeFilter;
class cISC4Occupant;
class cISCResExemplar;
class cSC4StaticFloraData;
template <class T> struct SC4Rect;

class cISC4FloraSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool AddStaticFloraData(cSC4StaticFloraData *data) = 0;   // slot 6
	virtual bool AddStaticFloraData(const cGZPersistResourceKey &key, cISCResExemplar *exemplar) = 0;   // slot 5
	virtual cSC4StaticFloraData *GetStaticFloraData(uint32_t type) = 0;
	virtual uint32_t GetAllFloraTypes(uint32_t *buffer, uint32_t &count) = 0;   // slot 9
	virtual void GetAllFloraTypes(std::vector<uint32_t> &types) = 0;   // slot 8
	virtual void GetAllFloraFamilyTypes(std::vector<uint32_t> &families) = 0;   // slot 10
	virtual bool IsFloraTypeValid(uint32_t type) = 0;
	virtual bool IsFloraFamilyTypeValid(uint32_t family) = 0;
	virtual uint32_t GetFloraTypesByFilter(std::hash_set<unsigned long> &types, cISC4FloraTypeFilter *filter) = 0;
	virtual uint32_t GetFloraTypesByFamily(std::hash_set<unsigned long> &types, uint32_t family) = 0;
	virtual bool LocationIsOKForNewFlora(uint32_t type, float x, float z, cISC4Occupant *ignoredOccupant) = 0;
	virtual uint32_t GetBestFloraTypeForLocation(float x, float z, float &score) = 0;
	virtual bool AddNewFloraOccupant(cISC4Occupant *pOccupant) = 0;   // slot 18
	virtual cISC4Occupant *AddNewFloraOccupant(uint32_t type, float *position, bool isForced) = 0;   // slot 17
	virtual bool DemolishFloraOccupant(cISC4Occupant *pOccupant, int32_t unknown2) = 0;
	virtual bool DemolishFloraInCellArea(const SC4Rect<int32_t> &rect, int32_t unknown2) = 0;   // slot 20
	virtual bool DemolishFloraInBoundingBox(const float *unknown1, const float *unknown2, int32_t unknown3) = 0;
	virtual int64_t GetCostOfOccupantDemolition(cISC4Occupant *pOccupant, int32_t unknown2) = 0;
	virtual bool KillFloraOccupant(cISC4Occupant *pOccupant) = 0;
	virtual bool SaveObliterated(cIGZPersistDBSegment *pSegment) = 0;
};

#endif
