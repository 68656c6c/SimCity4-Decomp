#include "cIGZOStream.h"
#include "cISC4Occupant.h"
#include "cSC4PathFinder.h"
#include "cSC4ProtectionSimulator.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$006D5D50")
bool cSC4PathFinder::Shutdown()
{
	if (isInitialized)
	{
		isInitialized = false;
		ReleasePathNodes();
		distanceX = 0;
		distanceZ = 0;
		return true;
	}
	return false;
}

struct gm12LN { gm12LN *next, *prev; int val; };
struct gm12AL { char pad_u1[0x184]; gm12LN *head; bool RemoveAmbienceLoop(int v); };
void RZSTLFree(void *block);
#pragma code_seg(".text$004E6240")
bool gm12AL::RemoveAmbienceLoop(int v) { gm12LN *h = head; for (gm12LN *n = h->next; n != h; n = n->next) { if (n->val == v) { gm12LN *nx = n->next; gm12LN *pv = n->prev; pv->next = nx; nx->prev = pv; RZSTLFree(n); return true; } } return false; }

#pragma code_seg(".text$006F5B00")
uint32_t cSC4ProtectionSimulator::GetMaxPossibleDispatchCount()
{
	uint32_t total = 0;
	uint32_t count = 0;
	for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
	{
		GetDispatchesAtStation(*it, 0, 0, &count);
		total += count;
	}
	return total;
}

#pragma code_seg(".text$005DAFF0")
cIGZOStream &operator<<(cIGZOStream &stream, const SC4OccupantList &occupants)
{
	stream.SetUint32(occupants.size());
	for (SC4OccupantList::const_iterator it = occupants.begin(); it != occupants.end(); ++it)
		SC4WriteGZSerializable(stream, *it);
	return stream;
}
#pragma code_seg()
