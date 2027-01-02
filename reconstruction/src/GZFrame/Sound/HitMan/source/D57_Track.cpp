// flags: o1
// NEAR MISSES (not matching; kept for reference):
//  cHitTrackPlayer::UpdatePitch 0x0093B508 - stack frame differs (value object and temporaries sit one slot lower)
//  cHitTrackPlayer::SpawnChild 0x0093C0EC - same code shape, but the local slots/registers differ (map, key, entry)
#include "cHitTrackPlayer.h"

cIGZService3AF85BB7 *RZGetService3AF85BB7();       // 0x00913CCA

#pragma code_seg()
#pragma code_seg(".text$0093C0EC")
bool cHitTrackPlayer::StartSndDependent(uint32_t id)
{
	cRZAutoRefCount<cI206077D2> child;
	uint32_t key;
	cIGZService3AF85BB7 *service = RZGetService3AF85BB7();
	service->CreateSound(id, 0, 0, 0x206077D2, child.AsPPVoid());
	if (child)
	{
		((std::list<cRZAutoRefCount<cIGZUnknown> > &)list98).push_back((cRZAutoRefCount<cIGZUnknown> &)child);
		cSndRef<cITrackPropMap> map;
		map = regs[0];
		
		cRZAutoRefCount<cIPropertyStore> childStore;
		if (child->QueryInterface(0xFD584467, (void **)&childStore.p))
		{
			cSndUint32Value *entry;
			for (bool more = map->First(&key, &entry); more; more = map->Next(&key, &entry))
			{
				cSndUint32Value *current = entry;
				if (!childStore->HasRegisterVal(key))
					childStore->SetRegisterVal(key, current->value, true);
			}
		}
		uint32_t p0 = GetRegisterVal(0xFF141C48);
		uint32_t p1 = GetRegisterVal(0xFF9250B3);
		uint32_t p2 = GetRegisterVal(0xFF9EC945);
		uint32_t p3 = GetRegisterVal(0xFF1885BE);
		child->Play(p0, p1, p2, p3);
		return true;
	}
	return false;
}

#pragma code_seg()

#pragma code_seg()

