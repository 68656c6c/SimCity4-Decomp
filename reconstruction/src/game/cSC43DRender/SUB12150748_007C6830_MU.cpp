#include <vector>
#include <float.h>
#include <math.h>
#include "cIS3DModelInstance.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"
#include "gzcom.h"
#include "cS3DVector3.h"
#include "SC4Rect.h"
#include "cISC4ViewObject3D.h"
#include "SC4QuadGrid.h"
#include "cSC43DRender.h"

struct cSC4PickContext {
    cS3DVector3 origin;
    cS3DVector3 direction;
    int x;
    int y;
    void *viewUtilities;
    cISC4OccupantFilter *filter;
    float distance;
};

#pragma code_seg(".text$007C6830")
bool cSC43DRender::Pick(int x, int y, const float *origin, const float *direction, cISC4OccupantFilter *filter, cIS3DModelInstance *&result)
{
    result = 0;
    cSC4PickContext info;
    info.origin.x = origin[0];
    info.origin.y = origin[1];
    info.origin.z = origin[2];
    info.direction.x = direction[0];
    info.direction.y = direction[1];
    info.direction.z = direction[2];
    info.viewUtilities = viewUtilities;
    bool found = false;
    info.x = x;
    info.y = y;
    info.filter = filter;
    info.distance = FLT_MAX;
    overlayElements.clear();

    SC4Rect<float> rect;
    GetViewportRayContainerRect(x, y, rect);
    if (quadGrid) {
        SC4QuadGridQuadrant *quads[6];
        int count = 6;
        quadGrid->GetQuadrantsOfScreenRect(rect, quads, count);
        for (int i = 0; i < count; i++) {
            SC4QuadGridElement **it = quads[i]->mElements.begin();
            SC4QuadGridElement **end = quads[i]->mElements.end();
            for (; it != end; ++it) {
                SC4QuadGridElement *elem = *it;
                if (!(elem->flags & SC4QuadGridElement::kPicked)) {
                    elem->flags |= SC4QuadGridElement::kPicked;
                    overlayElements.push_back(elem);
                }
            }
        }
    }

    if (terrainView) {
        cS3DVector3 hit;
        // the original copies both vectors before each call
        if (terrainView->Pick(cS3DVector3(info.origin), cS3DVector3(info.direction), drawContext, &hit.x)) {
            float dx = hit.x - info.origin.x;
            float dy = hit.y - info.origin.y;
            float dz = hit.z - info.origin.z;
            info.distance = (float)sqrt(dz * dz + dy * dy + dx * dx);
        } else {
            info.origin.y += 4.0f;
            if (terrainView->Pick(cS3DVector3(info.origin), cS3DVector3(info.direction), drawContext, &hit.x)) {
                float dx = hit.x - info.origin.x;
                float dy = hit.y - info.origin.y;
                float dz = hit.z - info.origin.z;
                info.distance = (float)sqrt(dz * dz + dy * dy + dx * dx);
            }
            info.origin.y -= 4.0f;
        }
    }

    int n = overlayElements.size();
    for (int i = 0; i < n; i++) {
        cIS3DModelInstance *model = overlayElements[i]->model;
        bool pass = true;
        if (info.filter) {
            pass = false;
            cIGZUnknown *owner = model->GetOwner();
            cISC4Occupant *occupant;
            if (owner && owner->QueryInterface(0x26bb767e, (void **)&occupant)) {
                if (info.filter->IsOccupantIncluded(occupant))
                    pass = true;
                occupant->Release();
            }
        }
        if (pass && model->Pick(&info)) {
            found = true;
            if (result)
                result->Release();
            result = model;
            model->AddRef();
        }
        overlayElements[i]->flags &= ~SC4QuadGridElement::kPicked;
    }
    return found;
}
#pragma code_seg()
