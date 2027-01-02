#include <stddef.h>
#include <new>
#include <algorithm>
#include <list>
#include "cRZAutoRefCount.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "SC4MessageIDs.h"



void *AllocObject_00612820(uint32_t size);   // 0x5E55E0
struct cSC4NetworkTool_00612820 : cIGZUnknown { bool QueryInterface(uint32_t iid, void **out); uint32_t AddRef(); uint32_t Release(); char pad_0x04[0x364]; cSC4NetworkTool_00612820(int type); void *operator new(size_t n) { return AllocObject_00612820(n); } void operator delete(void *); };   // 0x62C5F0
struct cISC4OccupantFilter_00612820 : cIGZUnknown { };
struct cSC4NetworkORFilter_00612820 : cISC4OccupantFilter_00612820 { bool QueryInterface(uint32_t iid, void **out); uint32_t AddRef(); uint32_t Release(); char pad_0x04[0xc]; cSC4NetworkORFilter_00612820(int networks); void *operator new(size_t n) { return AllocObject_00612820(n); } void operator delete(void *); };   // 0x61F530
struct cISC4OccupantManager_00612820
{
	virtual void vfn_0x00_00612820(); virtual void vfn_0x04_00612820(); virtual void vfn_0x08_00612820(); virtual void vfn_0x0c_00612820(); virtual void vfn_0x10_00612820(); virtual void vfn_0x14_00612820(); virtual void vfn_0x18_00612820(); virtual void vfn_0x1c(); virtual void vfn_0x20_00612820(); virtual void vfn_0x24_00612820(); virtual void vfn_0x28_00612820(); virtual void vfn_0x2c_00612820(); virtual void vfn_0x30_00612820(); virtual void vfn_0x34_00612820(); virtual void vfn_0x38_00612820(); virtual void vfn_0x3c_00612820(); virtual void vfn_0x40_00612820(); virtual void vfn_0x44_00612820(); virtual void vfn_0x48_00612820(); virtual void vfn_0x4c_00612820(); virtual void vfn_0x50_00612820(); virtual void vfn_0x54_00612820(); virtual void vfn_0x58_00612820(); virtual void vfn_0x5c_00612820(); virtual void vfn_0x60_00612820(); virtual void vfn_0x64_00612820(); virtual void vfn_0x68_00612820(); virtual void vfn_0x6c_00612820(); virtual void vfn_0x70_00612820(); virtual void vfn_0x74_00612820(); virtual void vfn_0x78_00612820(); virtual void vfn_0x7c_00612820();
	virtual bool GetFirstOccupantByStandardCityCell(void **out, int x, int z, cISC4OccupantFilter_00612820 *filter);   // +0x80
};
struct cIGZModel_00612820 : cIGZUnknown { };
struct sResourceKey_00612820 { uint32_t type, group, instance; };
struct cIGZPersistResourceManager_00612820
{
	virtual void vfn_0x00_00612820(); virtual void vfn_0x04_00612820(); virtual void vfn_0x08_00612820();
	virtual bool GetResource(const sResourceKey_00612820 &key, uint32_t iid, void **out, int a, int b);
};
struct sPosition_00612820 { float x, y, z; };
struct cSC4NetworkOccupantWithPreBuiltModel_00612820 : cIGZUnknown { void AddModel(cIGZModel_00612820 *model, const sPosition_00612820 &position, uint8_t rotation); };   // 0x61D120
struct sIntersectionPiece_00612820 { uint32_t type, baseId; };
extern const sIntersectionPiece_00612820 kIntersectionPieces_00612820[11];   // 0xAA7B50
extern cISC4OccupantManager_00612820 *gOccupantManager_00612820;             // 0xB43D0C
extern cIGZPersistResourceManager_00612820 *gResourceManager_00612820;       // 0xB43CA8
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_00612820;
typedef std::list<cISC4NetworkOccupant *, cGZAllocatorServiceSTLAllocator<cISC4NetworkOccupant *> > RetrofitList_00612820;

inline uint32_t FindPieceBase_00612820(uint32_t type)
{
	for (uint32_t i = 0; i < 11; ++i)
	{
		if (kIntersectionPieces_00612820[i].type == type)
			return kIntersectionPieces_00612820[i].baseId;
	}
	return 0;
}
// Releases the retrofitted occupant at the end of each pass (the original never tests it for null).
struct cReleaseOnExit_00612820
{
	cISC4NetworkOccupant *occupant;
	cReleaseOnExit_00612820(cISC4NetworkOccupant *occupant_) : occupant(occupant_) {}
	~cReleaseOnExit_00612820() { occupant->Release(); }
	cISC4NetworkOccupant *operator->() const { return occupant; }
};
struct cSC4NetworkManager_00612820
{
	virtual void vfn_0x00_00612820(); virtual void vfn_0x04_00612820(); virtual void vfn_0x08_00612820(); virtual void vfn_0x0c_00612820(); virtual void vfn_0x10_00612820(); virtual void vfn_0x14_00612820(); virtual void vfn_0x18_00612820(); virtual void vfn_0x1c(); virtual void vfn_0x20_00612820(); virtual void vfn_0x24_00612820(); virtual void vfn_0x28_00612820(); virtual void vfn_0x2c_00612820();
	virtual void GetAllIntersectionPieces_00612820(cISC4NetworkOccupant *occupant, OccupantList_00612820 &pieces, int a, int b);   // +0x30
	char pad_0x04[0x74];
	RetrofitList_00612820 retrofitList;   // +0x78
	void Retrofit();
};
#pragma code_seg(".text$00612820")
void cSC4NetworkManager_00612820::Retrofit()
{
	if (!retrofitList.empty())
	{
		cISC4OccupantManager_00612820 *occupantManager = gOccupantManager_00612820;
		cRZAutoRefCount<cSC4NetworkTool_00612820> tool_00612820(new cSC4NetworkTool_00612820(0));
		cRZAutoRefCount<cSC4NetworkORFilter_00612820> filter(new cSC4NetworkORFilter_00612820(0x1f4f));
		RetrofitList_00612820::iterator lastOccupant = retrofitList.end();
		for (RetrofitList_00612820::iterator it = retrofitList.begin(); it != lastOccupant; ++it)
		{
			cReleaseOnExit_00612820 occupant(*it);
			if (occupant->CheckForRetrofit())
			{
				OccupantList_00612820 pieces;
				GetAllIntersectionPieces_00612820(occupant.occupant, pieces, 0, 0);
				int x, z;
				if (!occupant->GetComplexPieceOrigin(x, z))
					continue;
				cRZAutoRefCount<cIGZUnknown> found;
				if (!occupantManager->GetFirstOccupantByStandardCityCell(found.AsPPVoid(), x, z, filter))
					continue;
				cRZAutoRefCount<cISC4NetworkOccupant> center;
				found->QueryInterface(0xa821ef94, center.AsPPVoid());
				uint32_t type = center->GetPathIDOverride();
				uint8_t rotationAndFlip = center->GetRotationAndFlip();
				uint32_t baseId = FindPieceBase_00612820(type);
				if (baseId == 0)
					continue;
				OccupantList_00612820::iterator last = pieces.end();
				int minX = 0, minZ = 0;
				for (OccupantList_00612820::iterator piece = pieces.begin(); piece != last; ++piece)
				{
					cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
					(*piece)->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid());
					uint32_t cellX, cellZ;
					networkOccupant->GetOccupiedCell(cellX, cellZ);
					int dx = cellX - x;
					int dz = cellZ - z;
					if (rotationAndFlip & 0x80)
						dx = -dx;
					if (rotationAndFlip & 2)
					{
						dx = -dx;
						dz = -dz;
					}
					if (rotationAndFlip & 1)
					{
						int oldX = dx;
						dx = dz;
						dz = -oldX;
					}
					minX = std::min(minX, dx);
					minZ = std::min(minZ, dz);
				}
				for (OccupantList_00612820::iterator piece2 = pieces.begin(); piece2 != last; ++piece2)
				{
					cISC4Occupant *pieceOccupant = *piece2;
					cRZAutoRefCount<cISC4NetworkOccupant> networkOccupant;
					pieceOccupant->QueryInterface(0xa821ef94, networkOccupant.AsPPVoid());
					uint32_t cellX, cellZ;
					networkOccupant->GetOccupiedCell(cellX, cellZ);
					int dx = cellX - x;
					int dz = cellZ - z;
					if (rotationAndFlip & 0x80)
						dx = -dx;
					if (rotationAndFlip & 2)
					{
						dx = -dx;
						dz = -dz;
					}
					if (rotationAndFlip & 1)
					{
						int oldX = dx;
						dx = dz;
						dz = -oldX;
					}
					uint32_t pieceId = (((dx - minX) << 4) - minZ + dz << 4) + baseId;
					cRZAutoRefCount<cSC4NetworkOccupantWithPreBuiltModel_00612820> preBuilt;
					if (pieceOccupant->QueryInterface(0x49c1a034, preBuilt.AsPPVoid()))
					{
						sResourceKey_00612820 key = { 0x6534284a, 0xa8434037, pieceId };
						cIGZModel_00612820 *model;
						if (gResourceManager_00612820->GetResource(key, 0xa52160f5, (void **)&model, 0, 0))
						{
							sPosition_00612820 position = { 0.0f, 0.0f, 0.0f };
							preBuilt->AddModel(model, position, rotationAndFlip & 3);
							model->Release();
							model = 0;
						}
					}
					networkOccupant->SetPathIDOverride(0);
					networkOccupant->SetQuadDraw(pieceId, rotationAndFlip);
					networkOccupant->ClearNetworkFlag(0x2000000);
					networkOccupant->ClearNetworkFlag(0x4000000);
					networkOccupant->SetNetworkFlag(0x8000000);
					networkOccupant->SetRetrofitFlag(0);
					pieceOccupant->PostOccupantMessage(kSC4MessageChangeOccupant, 0);
					pieceOccupant->Release();
				}
			}
		}
		retrofitList.clear();
	}
}
#pragma code_seg()
