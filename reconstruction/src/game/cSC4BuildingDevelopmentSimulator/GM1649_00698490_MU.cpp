#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZVariant.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cS3DVector3.h"
#include "cSCPropertyHolder.h"
#include "cSC4BuildingDevelopmentSimulator.h"

struct BuildingKeyNode_00698490 { BuildingKeyNode_00698490 *next; uint32_t buildingType; cGZPersistResourceKey key; };
struct BuildingKeyBuckets_00698490 { BuildingKeyNode_00698490 **first; BuildingKeyNode_00698490 **last; };
extern BuildingKeyBuckets_00698490 g_ht490_00698490;   // 0x00B4854C, the buckets of mBuildingExemplarKeyMap

__forceinline BuildingKeyNode_00698490 *FindBuildingKey_00698490(uint32_t buildingType)
{
	BuildingKeyNode_00698490 *node = g_ht490_00698490.first[buildingType % static_cast<uint32_t>(g_ht490_00698490.last - g_ht490_00698490.first)];
	while (node && node->buildingType != buildingType)
		node = node->next;
	return node;
}

#pragma code_seg(".text$00698490")
bool cSC4BuildingDevelopmentSimulator::LoadBuildingProperties(cISC4BuildingOccupant *building, uint32_t buildingType)
{
	cISC4Occupant *occupant = building->AsOccupant();
	occupant->AsPropertyHolder();
	cISCExemplarPropertyHolder *holder = 0;
	occupant->QueryInterface(0x0ac2b5f7, reinterpret_cast<void **>(&holder));
	if (buildingType == 0)
		buildingType = building->GetBuildingType();
	BuildingKeyNode_00698490 *node = FindBuildingKey_00698490(buildingType);
	if (node) {
		cISCResExemplar *exemplar;
		if (resourceManager->GetResource(node->key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0)) {
			holder->SetResExemplar(exemplar);
			const cISCProperty *size = occupant->AsPropertyHolder()->GetProperty(0x27812810);
			if (size) {
				cS3DVector3 origin(0.0f, 0.0f, 0.0f);
				const float *dimensions = size->GetPropertyValue()->RefFloat32();
				building->SetBoundingBox(&origin.x, dimensions);
			}
			exemplar->Release();
		}
	}
	if (holder)
		holder->Release();
	return true;
}
#pragma code_seg()
