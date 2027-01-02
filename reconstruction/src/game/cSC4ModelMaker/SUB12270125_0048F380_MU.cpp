#include "cGZPersistResourceKey.h"
#include "cIGZFramework.h"
#include "cIGZVariant.h"
#include "cIS3DModelInstance.h"
#include "cIS3DTextureBindingFactory.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4PropOccupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4ModelMaker.h"
#include "cSCPropertyHelp.h"
#include "SC4RenderPropertyDescriptions.h"

struct cS3DMaterial_0048F380
{
	char pad_0x00[0x0b];
	uint8_t textureCount;                         // +0x0B, 2 with an effect texture
	char pad_0x0c[4];
	cS3DTextureBinding *texture;                  // +0x10
	char pad_0x14[0x0c];
	uint32_t effectInstance;                      // +0x20
	cRZAutoRefCount<cS3DTextureBinding> effectTexture;
	uint8_t field_0x28, field_0x29, field_0x2a, field_0x2b;
	uint8_t field_0x2c, field_0x2d, field_0x2e, field_0x2f;
	float effectScale;                            // +0x30
};

class cIS3DMeshAndMaterial
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t Count() = 0;   // slot 3, the parts of the mesh
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual cS3DMaterial_0048F380 *GetMaterial(uint32_t part) = 0;
};

class cS3DTextureBindingInfo
{
public:
	uint32_t group, instance;
	uint32_t unknown_0x08[5];
};

struct TextureBindingFactoryPtr_0048F380
{
	TextureBindingFactoryPtr_0048F380() : factory(0) {}
	~TextureBindingFactoryPtr_0048F380();   // 0x004495C0

	cIS3DTextureBindingFactory *factory;
};

// called in 0x00490820 and not expanded
template <> cRZAutoRefCount<cS3DTextureBinding> &cRZAutoRefCount<cS3DTextureBinding>::operator=(const cRZAutoRefCount<cS3DTextureBinding> &other);   // 0x0048EE10

extern cSC4RenderProperties *gRenderProperties;
enum { kSplatTextureScale = 1 };   // of the fractions
cIGZFramework *RZGetFramework();   // 0x008793EC

// cRZStackAllocator::New, which two of the helpers show expanded.
inline cIS3DModelInstance **NewModels(SC4ModelArray &array, uint32_t count)
{
	array.heap = 0;
	array.count = count;
	if (count < 10)
		return array.local;
	array.heap = (cIS3DModelInstance **)operator new(count * 4);
	return array.heap;
}

// The three helpers of ApplyLotStateEffect take the models in eax, which cl does only for static functions next to their caller.
#pragma code_seg(".text$0048F380")
static __declspec(noinline) bool ClearModelEffects(cISC43DPlaceableObject *models)
{
	uint32_t count = models->GetModelCount();
	bool changed = false;
	if (count != 0)
	{
		SC4ModelArray array;
		cIS3DModelInstance **instances = NewModels(array, count);
		models->GetModels(instances, count);
		for (uint32_t i = 0; i < count; i++)
		{
			cIS3DMeshAndMaterial *mesh = 0;
			if (instances[i]->QueryInterface(0x26a68448, (void **)&mesh))
			{
				uint32_t partCount = mesh->Count();
				for (uint32_t part = 0; part < partCount; part++)
				{
					cS3DMaterial_0048F380 *material = mesh->GetMaterial(part);
					if (material->textureCount > 1)
					{
						material->textureCount = 1;
						material->effectTexture.AsPPVoid();   // only releases the texture
						changed = true;
					}
				}
				mesh->Release();
			}
		}
	}
	return changed;
}
#pragma code_seg()

#pragma code_seg(".text$004906B0")
static __declspec(noinline) void SetModelEffect(cISC43DPlaceableObject *models, cS3DTextureBinding *texture, uint8_t value_0x2c, bool replaces)
{
	uint32_t count = models->GetModelCount();
	float scale = gRenderProperties->floatProperties[kSplatTextureScale].value.real;
	if (count != 0)
	{
		SC4ModelArray array;
		cIS3DModelInstance **instances = NewModels(array, count);
		models->GetModels(instances, count);
		for (uint32_t i = 0; i < count; i++)
		{
			cIS3DMeshAndMaterial *mesh = 0;
			if (instances[i]->QueryInterface(0x26a68448, (void **)&mesh))
			{
				uint32_t partCount = mesh->Count();
				for (uint32_t part = 0; part < partCount; part++)
				{
					cS3DMaterial_0048F380 *material = mesh->GetMaterial(part);
					material->textureCount = 2;
					material->effectTexture = texture;
					material->field_0x2c = value_0x2c;
					material->field_0x2e = 1;
					material->effectScale = scale;
					if (replaces)
					{
						material->field_0x28 = 2;
						material->field_0x29 = 2;
						material->field_0x2a = 0;
						material->field_0x2b = 0;
					}
					else
					{
						material->field_0x28 = 3;
						material->field_0x29 = 3;
						material->field_0x2a = 1;
						material->field_0x2b = 1;
					}
				}
				mesh->Release();
			}
		}
	}
}
#pragma code_seg()

#pragma code_seg(".text$00490820")
static __declspec(noinline) bool ApplyModelEffect(cISC43DPlaceableObject *models, uint32_t instanceOffset, uint8_t value_0x2c, bool replaces)
{
	TextureBindingFactoryPtr_0048F380 service;
	if (cIGZFramework *framework = RZGetFramework())
		framework->GetSystemService(0x1ac0e11a, 0xfac0e219, reinterpret_cast<void **>(&service));
	if (!service.factory)
		return false;
	uint32_t count = models->GetModelCount();
	bool changed = false;
	if (count != 0)
	{
		SC4ModelArray array;
		cIS3DModelInstance **instances = array.New(count);
		models->GetModels(instances, count);
		for (uint32_t i = 0; i < count; i++)
		{
			cIS3DMeshAndMaterial *mesh = 0;
			if (instances[i]->QueryInterface(0x26a68448, (void **)&mesh))
			{
				uint32_t partCount = mesh->Count();
				for (uint32_t part = 0; part < partCount; part++)
				{
					cS3DMaterial_0048F380 *material = mesh->GetMaterial(part);
					if (material->textureCount > 0 && material->texture != 0)
					{
						material->textureCount = 1;
						material->effectTexture.AsPPVoid();   // only releases the texture
						cS3DTextureBindingInfo info;
						service.factory->GetBindingInfo(material->texture, &info);
						if (info.instance != 0)
						{
							cRZAutoRefCount<cS3DTextureBinding> effectTexture;
							cGZPersistResourceKey key;
							key.type = 0x7ab50e44;
							key.group = info.group;
							key.instance = info.instance + instanceOffset;
							bool found = service.factory->GetBinding(key, (cS3DTextureBinding **)&effectTexture);
							if (found)
							{
								material->effectInstance = info.instance + instanceOffset;
								material->textureCount = 2;
								material->effectTexture = effectTexture;
								material->field_0x2c = value_0x2c;
								material->field_0x2d = 0;
								material->field_0x2e = 0;
								material->effectScale = 1.0f;
								if (replaces)
								{
									material->field_0x28 = 2;
									material->field_0x29 = 2;
									material->field_0x2a = 0;
									material->field_0x2b = 0;
								}
								else
								{
									material->field_0x28 = 3;
									material->field_0x29 = 3;
									material->field_0x2a = 1;
									material->field_0x2b = 1;
								}
							}
							changed |= found;
						}
					}
				}
				mesh->Release();
			}
		}
	}
	return changed;
}
#pragma code_seg()

// Shows the state of a lot on the models of an occupant: states 2 to 6 put a texture over them, 0 takes it away or puts the lit windows on.
#pragma code_seg(".text$004933A0")
bool cSC4ModelMaker::ApplyLotStateEffect(cISC4Occupant *occupant, uint32_t, uint32_t state, uint32_t)
{
	cRZAutoRefCount<cISC43DPlaceableObject> models(occupant->GetPlaceableObject());
	uint8_t hasOwnEffect = 0;
	cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x9f00e59, hasOwnEffect);
	if (hasOwnEffect)
		return true;
	cS3DTextureBinding *texture = 0;
	switch (state)
	{
	case 2:
		if (!effectTextures[0])
			RebuildDynamicTexture(0);
		texture = effectTextures[0];
		break;
	case 3:
		if (!effectTextures[1])
			RebuildDynamicTexture(1);
		texture = effectTextures[1];
		break;
	case 5:
		if (!effectTextures[2])
			RebuildDynamicTexture(2);
		texture = effectTextures[2];
		break;
	case 6:
		if (!effectTextures[3])
			RebuildDynamicTexture(3);
		texture = effectTextures[3];
		break;
	case 4:
		if (!effectTextures[4])
			RebuildDynamicTexture(4);
		texture = effectTextures[4];
		break;
	case 0:
	{
		cRZAutoRefCount<cISC4BuildingOccupant> building;
		cRZAutoRefCount<cISC4NetworkOccupant> network;
		cRZAutoRefCount<cISC4PropOccupant> prop;
		bool isLit = false;
		if (occupant->QueryInterface(0x87dda3a9, building.AsPPVoid()))
			isLit = building->IsLit();
		else if (occupant->QueryInterface(0xa821ef94, network.AsPPVoid()))
			isLit = network->IsLit();
		else if (occupant->QueryInterface(0xe9793a65, prop.AsPPVoid()))
		{
			const cISCProperty *property = occupant->AsPropertyHolder()->GetProperty(0x4a9f188b);
			if (property && const_cast<cIGZVariant *>(property->GetPropertyValue())->AsBool())
			{
				SC4Rect<int32_t> cells;
				prop->AsOccupant()->GetBoundingCityCells(cells);
				cISC4Lot *lot = lotManager->GetLot((cells.left + cells.right) >> 1, (cells.top + cells.bottom) >> 1, false);
				if (lot)
				{
					cISC4BuildingOccupant *lotBuilding = lot->GetBuilding();
					if (lotBuilding)
						isLit = lotBuilding->IsLit();
				}
			}
		}
		if (isLit && ApplyModelEffect(models, 0x8000, 2, true))
		{
			ChangeModels(occupant, 0x278128a0, 2);
			return true;
		}
		break;
	}
	}
	if (texture)
	{
		SetModelEffect(models, texture, 2, false);
		ChangeModels(occupant, 0x278128a0, 2);
		return true;
	}
	if (ClearModelEffects(models))
		ChangeModels(occupant, 0x278128a0, 2);
	return true;
}
#pragma code_seg()
