// flags: o1
// NEAR MISSES (not matching; kept for reference):
//  cHitTrackPlayer::UpdatePitch 0x0093B508 - stack frame differs (value object and temporaries sit one slot lower)
//  cHitTrackPlayer::SpawnChild 0x0093C0EC - same code shape, but the local slots/registers differ (map, key, entry)
#include "cHitTrackPlayer.h"

#pragma code_seg(".text$0093B508")
bool cHitTrackPlayer::UpdatePitch()
{
	if (!a7c)
		return false;
	cRZAutoRefCount<cI206077D2> snd;
	a7c->QueryInterface(0x206077D2, (void **)&snd.p);
	if (!snd->IsLoaded())
		return false;
	if (!HasRegisterVal(0xFF099DB2))
	{
		cSndUint32Value value(snd->GetOriginalFrequency());
		cRZAutoRefCount<cITrackPropMap> map;
		if (GetTrackDef(0xEBB10CDD, (void **)&map.p))
			map->Find(0xFF099DB2, value);
		SetRegisterVal(0xFF099DB2, value.value, false);
	}
	int semitonesUp = GetRegisterVal(0xFF8DCFD8);
	int semitonesDown = GetRegisterVal(0xFF69510B);
	int frequency = GetRegisterVal(0xFF099DB2);
	if (semitonesUp || semitonesDown)
	{
		double base = frequency;
		double high = base;
		if (semitonesUp)
			high = SndPow(1.0594630943592953, semitonesUp) * base;
		double low = base;
		if (semitonesDown)
			low = SndPow(1.0594630943592953, semitonesDown) * base;
		frequency = RZGetServiceBB1BD9A8()->Random((int)low, (int)high);
		SetRegisterVal(0xFF099DB2, frequency, true);
	}
	a7c->SetRegisterVal(0xFF099DB2, frequency, false);
	if (HasRegisterVal(0xFF3071B9))
		Slot32(0xFF3071B9);
	if (HasRegisterVal(0xFF86FE79))
		Slot32(0xFF86FE79);
	return true;
}

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
