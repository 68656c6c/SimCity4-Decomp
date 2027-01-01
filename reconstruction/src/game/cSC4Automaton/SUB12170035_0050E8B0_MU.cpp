#include <vector>
#include "cSC4Automaton.h"

class SC4ViewUtilities
{
public:
	void FUN_007f66a0(int *zoom, int *rotation);   // GetZoomAndRotation
};

extern SC4ViewUtilities *DAT_00b43dd8_0050E8B0;

bool FUN_007fede0_0050E8B0(const cGZPersistResourceKey &key, cIS3DModelInstanceAnimated **model);   // GetAnimatedModelFromResourceKey
bool FUN_005ff510_0050E8B0(const cISCPropertyHolder *properties, uint32_t id, std::vector<uint32_t> &values);   // cSCPropertyHelp::GetPropertyValue

#pragma code_seg(".text$0050E8B0")
bool cSC4Automaton::LoadModels()
{
	int zoom;
	bool loaded = false;
	cIS3DModelInstanceAnimated *model = 0;
	if (models.empty())
	{
		if (modelKeys.empty() && animationKey.instance != 0)
			modelKeys.push_back(animationKey);
		for (std::vector<cGZPersistResourceKey>::iterator it = modelKeys.begin(); it != modelKeys.end(); it++)
		{
			cGZPersistResourceKey key = *it;
			if (!FUN_007fede0_0050E8B0(key, &model))
				return false;
			models.push_back(model);
			cIS3DModelInstance *instance = model->AsModelInstance();
			if (it == modelKeys.begin())
			{
				cS3DBox3 box;
				instance->GetWorldBounds(reinterpret_cast<cS3DBoundingBox &>(box));
				radius = (box.max.z - box.min.z) * 0.5f;
				if (radius > 32.0f)
					radius = 32.0f;
			}
			model->SetOpacity(true, 0.0f);
			PositionModelInstance(instance);
			cISC4Occupant *owner = this;
			instance->SetOwner(owner);
			instance->SetProperties(3);
			int rotation;
			DAT_00b43dd8_0050E8B0->FUN_007f66a0(&zoom, &rotation);
			model->SetZoomAndRotation(zoom, rotation);
			loaded = true;
		}
		std::vector<uint32_t> auxiliaryModels;
		if (FUN_005ff510_0050E8B0(AsPropertyHolder(), 0xcc21420d, auxiliaryModels))
		{
			uint32_t *end = auxiliaryModels.end();
			uint32_t *it = auxiliaryModels.begin();
			while (it != end)
			{
				uint32_t which = *it;
				if (which > 0 && which < 4)
				{
					cIS3DModelInstanceAnimated *auxiliary = 0;
					LoadAuxiliaryModel(static_cast<AuxiliaryModelSpecifier>(which), &auxiliary);
					if (auxiliary)
						auxiliary->Release();
				}
				it++;
			}
		}
	}
	UpdateOpacity(0.0f);
	InitLighting();
	return loaded;
}
#pragma code_seg()
