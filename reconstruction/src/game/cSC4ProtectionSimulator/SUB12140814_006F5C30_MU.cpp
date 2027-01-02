#include "cSC4ProtectionSimulator.h"

void AddRadiusEffect(std::vector<std::vector<int16_t> > &tracts, int32_t tractCountX, int32_t tractCountZ, int32_t tractX, int32_t tractZ, float radius, float strength, float strengthAtEdge);   // 0x005E4500, in cSC4MapUtilities on the Mac
void *G20NewArray_006F5C30(unsigned n);     // 0x005E55E0
void G84L_DelArr_006F5C30(void *p);         // 0x005E5620
extern cISC4DispatchManager *gDispatchManager_00B43D04;
template <class T> struct TmpArray_006F5C30 {
	unsigned capacity;
	T *heap;
	T buf[64];
	__forceinline TmpArray_006F5C30() : capacity(0xffffffff), heap(0) {}
	__forceinline T *Get(unsigned n) {
		if (capacity == 0xffffffff) {
			capacity = n;
			if (n < 64)
				return buf;
			heap = (T *)G20NewArray_006F5C30(n * sizeof(T));
			return heap;
		}
		return (T *)G20NewArray_006F5C30(n * sizeof(T));
	}
	__forceinline ~TmpArray_006F5C30() {
		if (capacity != 0xffffffff && heap)
			G84L_DelArr_006F5C30(heap);
	}
};

#pragma code_seg(".text$006F5C30")
void cSC4ProtectionSimulator::UpdateUnadjustedProtectionGrid()
{
	float scale = unadjustedGrid->GetOneOverTractWidthX();
	int32_t tractCountX = unadjustedGrid->GetTractCountX();
	int32_t tractCountZ = unadjustedGrid->GetTractCountZ();
	unadjustedGrid->SetTractValues(0);
	std::vector<std::vector<int16_t> > &tracts = unadjustedGrid->GetGridData();
	ProtectionEffect effect;
	for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
	{
		ProtectionGetStationEffect(*it, &effect);
		AddRadiusEffect(tracts, tractCountX, tractCountZ, (int32_t)(effect.x * scale), (int32_t)(effect.z * scale), effect.radius * scale, (float)effect.strength, (float)effect.strengthAtEdge);
	}
	cISC4DispatchManager *dispatchManager = gDispatchManager_00B43D04;
	if (dispatchManager)
	{
		TmpArray_006F5C30<uint32_t> buffer;
		uint32_t dispatchType = ProtectionGetDispatchType();
		uint32_t count = dispatchManager->GetDispatchCount(dispatchType);
		uint32_t *dispatchIDs = buffer.Get(count);
		if (count > 0)
		{
			dispatchManager->GetDispatchIDArray(dispatchType, dispatchIDs, count);
			for (uint32_t i = 0; i < count; i++)
			{
				cISC4DispatchManager::DispatchInfo info;
				if (dispatchManager->GetDispatchInfo(dispatchIDs[i], info) && info.isActive)
				{
					ProtectionGetDispatchEffect(info.station, &effect);
					AddRadiusEffect(tracts, tractCountX, tractCountZ, (int32_t)(info.position.x * scale), (int32_t)(info.position.z * scale), effect.radius * scale, (float)effect.strength, (float)effect.strengthAtEdge);
				}
			}
		}
	}
}
#pragma code_seg()
