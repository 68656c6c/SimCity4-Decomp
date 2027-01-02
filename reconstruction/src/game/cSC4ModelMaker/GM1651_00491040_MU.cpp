#include "cIGZVariant.h"
#include "cIS3DModelInstance.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cS3DBox3.h"
#include "cSC4ModelMaker.h"
#include "cSCPropertyHelp.h"

// The walls of a foundation as a model, 0x278 bytes. Names of the functions from the Mac build; only what is used here is declared.
class cSC4FoundationModel : public virtual cIS3DModelInstance
{
public:
	cSC4FoundationModel();   // 0x005D5D70
	static void *operator new(size_t size);   // 0x005D5500
	virtual void vfn_0x00();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZUnknown *GetOwner();
	virtual void SetOwner(cIGZUnknown *);
	virtual void *GetCustomData();
	virtual void SetCustomData(void *);
	virtual void GetBounds(cS3DBoundingBox &);
	virtual void GetWorldBounds(cS3DBoundingBox &);
	virtual void GetTransform(cS3DTransform &);
	virtual void SetTransform(const cS3DTransform &);
	virtual bool Pick(cSC4PickContext *);
	virtual int32_t Draw(SC4DrawContext *, bool);
	virtual int32_t GetProperties();
	virtual void SetProperties(int32_t);
	virtual SC4DrawAttributes GetDrawAttributes() const;
	virtual void SetDrawAttributes(SC4DrawAttributes &);
	virtual void GetSortValue(uint32_t &) const;
	virtual cIS3DResModel *GetResModel() const;
	void SetTextureIDs(uint32_t *, uint32_t *);   // 0x005D5360
	void SetTextureWorldSize(float width, float height);   // 0x005D53B0
	void SetWorldBounds(const cS3DBox3 &bounds);   // 0x005D5A60
	bool AdjustHeightToTerrain(bool);   // 0x005D5A90

	char pad_0x08[0x270 - 0x08];
};

#pragma code_seg(".text$00491040")
bool cSC4ModelMaker::LoadFoundationModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType)
{
	if (!cSC4ModelMakerUtility::FoundationOccupantUsesBuildingStyleModels(occupant))
	{
		cISCPropertyHolder *properties = occupant->AsPropertyHolder();
		float width = 16.0f;
		uint32_t *firstTextures = 0;
		uint32_t *secondTextures = 0;
		float height = 16.0f;
		uint32_t unused = 0;
		const cISCProperty *property = properties->GetProperty(0x68fcff37);
		if (property)
			firstTextures = property->GetPropertyValue()->RefUint32();
		cSCPropertyHelp::GetPropertyValue(properties, 0xc911eda0, width);
		property = properties->GetProperty(0x68fcff38);
		if (property)
			secondTextures = property->GetPropertyValue()->RefUint32();
		cSCPropertyHelp::GetPropertyValue(properties, 0xc911eda1, height);
		cSCPropertyHelp::GetPropertyValue(properties, 0x88fcc3e3, (float &)unused);
		cSC4FoundationModel *model = new cSC4FoundationModel;
		cS3DBox3 bounds;
		model->AddRef();
		model->SetTextureIDs(firstTextures, secondTextures);
		model->SetTextureWorldSize(width, height);
		occupant->GetBoundingBox(&bounds.min, &bounds.max);
		bounds.max.y = bounds.max.y + 0.2f;
		model->SetWorldBounds(bounds);
		model->AdjustHeightToTerrain(true);
		model->SetOwner(occupant);
		cIS3DModelInstance *instance = model;
		occupant->GetPlaceableObject()->AddModel(instance);
		model->Release();
		return true;
	}
	return LoadModelsCommon(occupant, zoom, rotation, occupantType);
}
#pragma code_seg()
