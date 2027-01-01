#include "cSC4Automaton.h"

bool __cdecl GetAnimatedModelFromResourceKey_0050E4D0(const cGZPersistResourceKey &key, cIS3DModelInstanceAnimated **out);

class SC4ViewUtilities_0050E4D0 {
public:
    void GetZoomAndRotation(int *zoom, int *rot);
};
extern SC4ViewUtilities_0050E4D0 *gViewUtilities_0050E4D0;

#pragma code_seg(".text$0050E4D0")
cIS3DModelInstanceAnimated *cSC4Automaton::AddModelInstance(const cGZPersistResourceKey &key)
{
    cIS3DModelInstanceAnimated *model = 0;
    if (key.instance != 0)
    {
        if (animationKey.instance == 0)
        {
            animationKey = key;
            modelInstance = animationKey.instance;
        }
        bool visible = (occupantFlags & 2) != 0;
        if (visible)
        {
            PlaceInRenderer(false);
        }
        if (GetAnimatedModelFromResourceKey_0050E4D0(key, &model))
        {
            cIS3DModelInstance *instance = model->AsModelInstance();
            cISC4Occupant *owner = this;
            instance->SetOwner(owner);
            instance->SetProperties(1);
            int zoom, rotation;
            gViewUtilities_0050E4D0->GetZoomAndRotation(&zoom, &rotation);
            model->SetZoomAndRotation(zoom, rotation);
            PositionModelInstance(model);
            models.push_back(model);
            modelKeys.push_back(key);
        }
        if (visible)
        {
            PlaceInRenderer(true);
        }
        InitLighting();
    }
    return model;
}
#pragma code_seg()
