#include "cISC4LotManager.h"
#include "cSC4Airplane.h"

extern "C" double fabs(double);
#pragma intrinsic(sqrt, fabs)
extern cISC4LotManager * g_b43d08_00504590;
extern int g_b21c84_00504590;
extern cS3DVector3 g_b09a04_00504590;
#pragma code_seg(".text$00504590")
void cSC4Airplane::AI_PursueGoal(float elapsed)
{
    float k;
    switch (reinterpret_cast<int32_t>(GetBehavior()))   // the type of the state
    {
        case 0x39:
        if (FindFireNearLocation(fireLocation, destination))
        {
            if (dropsLeft > 0)
            {
                SetDispatchState(3);
                PushState(0x35, 0, -1.0f, false, 0, 0, 0);
                PushState(0x33, 0, -1.0f, false, 0, 0, 0);
                return;
            }
            goto a4;
        }
        if (dropsLeft <= 0)
        {
            a4:
            SetDispatchState(4);
            PushState(0x32, 0, -1.0f, false, 0, 0, 0);
            return;
        }
        PopState();
        SetDispatchState(3);
        PushState(0x32, 0, -1.0f, false, 0, 0, 0);
        PushState(0x35, 0, -1.0f, false, 0, 0, 0);
        PushState(0x33, 0, -1.0f, false, 0, 0, 0);
        return;
        case 0x33:
        {
            cS3DVector3* goal = &destination;
            ClipToWorld(*goal);
            if (((float)fabs(goal->x - g_b09a04_00504590.x) < 0.0001f && (float)fabs(goal->y - g_b09a04_00504590.y) < 0.0001f && (float)fabs(goal->z - g_b09a04_00504590.z) < 0.0001f)
            || AI_GotoDestination(*goal, elapsed))
            {
                PopState();
            }
            return;
        }
        case 0x35:
        SetDispatchState(5);
        if (!isDropping)
        {
            isDropping = true;
            dropTime = 2.0f;
            dropsLeft--;
        }
        if (dropTime <= 0.0f)
        {
            isDropping = false;
            PopState();
        }
        return;
        case 0x32:
        if (dispatchState != 4 && dispatchState != 0)
        {
            SetDispatchState(6);
        }
        if (AI_Land(elapsed))
        {
            SetDispatchState(0);
            PopState();
        }
        return;
        default:
        PopState();
        case 0:
        if (airplaneState > kStateOnGround)
        {
            PushState(0x32, 0, -1.0f, false, 0, 0, 0);
            return;
        }
        if (airplaneState == kStateOnGround)
        {
            AI_Stop(elapsed);
        }
        if (airplaneState == kStateStopped)
        {
            cISC4LotManager *lots = g_b43d08_00504590;
            cISC4Lot *lot = lots->GetLot(position);
            if (lot != lots->GetLot(parkingPosition))
            {
                float t = GetOpacity();
                if (t == 0.0f)
                {
                    position = parkingPosition;
                    float z = velocity.z, y = velocity.y, x = velocity.x;
                    float l2 = x * x + y * y + z * z;
                    if (l2 > 0.0f)
                    {
                        k = 0.0f / (float)sqrt(l2);
                        velocity.x = k * velocity.x;
                        velocity.y = k * velocity.y;
                        velocity.z = k * velocity.z;
                    }
                    SetOpacity(1.0f, reinterpret_cast<const float &>(g_b21c84_00504590));
                    return;
                }
                if (t == 1.0f)
                {
                    SetOpacity(0.0f, reinterpret_cast<const float &>(g_b21c84_00504590));
                }
            }
        }
        return;
    }
}
#pragma code_seg()
