#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSCPropertyHelp.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$0069D130")
void cSC4BuildingDevelopmentSimulator::InitStaticDataFromExemplar(const cGZPersistResourceKey &key, void *)
{
	cISCResExemplar *exemplar = 0;
	if (DAT_00b43ca8->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0)) {
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		uint32_t exemplarType = 0;
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x10, exemplarType)) {
			switch (exemplarType) {
			case 2: AddBuildingData(key); break;
			case 0x11: AddFoundationData(key); break;
			case 0x15: AddLotRetainingWallData(key); break;
			}
		}
	}
	if (exemplar)
		exemplar->Release();
}
#pragma code_seg()
