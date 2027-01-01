#include "cISC4Simulator.h"
#include "cISC4View3DWin.h"
#include "cS3DTransform.h"
#include "cSC4Airplane.h"
extern "C" double fabs(double);
#pragma intrinsic(sqrt, fabs)
extern cISC4View3DWin *DAT_00b43dc4_004FF3F0;
extern cISC4Simulator *DAT_00b43d5c_004FF3F0;
#pragma code_seg(".text$004FF3F0")
void cSC4Airplane::UpdateEffects()
{
    bool normal = DAT_00b43dc4_004FF3F0->GetCurrentViewLevel() == 1;
    {
        bool paused;
        if (DAT_00b43d5c_004FF3F0->IsPaused() && !DAT_00b43d5c_004FF3F0->IsEmergencyPaused())
        {
            paused = true;
        }
        else
        {
            paused = false;
        }
        if (propStillEffect && propEffect)
        {
            if (!((float)fabs(controls.throttle) > 0.0001f) && !((float)fabs(controls.yaw) > 0.0001f) && !(velocity.Length() > 0.1f))
            {
                if (propEffect->IsStarted())
                {
                    propEffect->Stop(1);
                    propStillEffect->Start(0);
                }
            }
            else
            {
                if (!propEffect->IsStarted())
                {
                    propEffect->Start(0);
                    propStillEffect->Stop(1);
                }
            }
        }
        if (indicatorEffect)
        {
            if (normal && !paused && FindState(0x10))
            {
                float alt = GetAltitude(position);
                cS3DVector3 p; p.x = position.x; p.y = alt; p.z = position.z;
                cS3DTransform x;
                x.position = p;
                x.rotation.rows[0].x = 1.0f;
                x.rotation.rows[1].x = 0.0f;
                x.rotation.rows[2].x = 0.0f;
                x.rotation.rows[0].y = 0.0f;
                x.rotation.rows[1].y = 1.0f;
                x.rotation.rows[2].y = 0.0f;
                x.rotation.rows[0].z = 0.0f;
                x.rotation.rows[1].z = 0.0f;
                x.rotation.rows[2].z = 1.0f;
                x.scale = 1.0f;
                x.changeFlags = cS3DTransform::kTranslated;
                x.changeCount = 1;
                indicatorEffect->SetEffectTransform(x);
                if (!indicatorEffect->IsStarted())
                {
                    indicatorEffect->Start(0);
                }
            }
            else
            {
                if (indicatorEffect->IsStarted())
                {
                    indicatorEffect->Stop(0);
                }
            }
        }
        cISC4VisualEffect *e = dropEffect;
        if (e)
        {
            if (airplaneState <= kStateOnGround)
            {
                isDropping = false;
            }
            if (normal && !paused && isDropping)
            {
                e->Start(0);
            }
            else
            {
                e->Stop(0);
            }
            if (IsOccupantGroup(0x4311))
            {
                cS3DTransform x;
                x.scale = 1.0f;
                x.rotation.rows[0].x = 1.0f;
                x.rotation.rows[1].x = 0.0f;
                x.rotation.rows[2].x = 0.0f;
                x.rotation.rows[0].y = 0.0f;
                x.rotation.rows[1].y = 1.0f;
                x.rotation.rows[2].y = 0.0f;
                x.rotation.rows[0].z = 0.0f;
                x.rotation.rows[1].z = 0.0f;
                x.rotation.rows[2].z = 1.0f;
x.position = position;
                x.changeFlags = cS3DTransform::kTranslated;
                x.changeCount = 3;
                dropEffect->SetSourceTransform(x);
            }
        }
    }
    cSC4Automaton::UpdateEffects();
}
#pragma code_seg()
