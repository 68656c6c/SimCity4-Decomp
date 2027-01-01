#include "cSC4Airplane.h"

extern "C" double __cdecl acos(double);
#pragma intrinsic(sqrt, acos)
extern const float g_one_b098f4_005004A0;
extern const float g_minTurn_b0992c_005004A0;
extern const float g_done_b09930_005004A0;
inline void Normalize(cS3DVector3 &v)
{
        float inv = g_one_b098f4_005004A0 / (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
__forceinline float Clamp_005004A0(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
#pragma code_seg(".text$005004A0")
bool cSC4Airplane::AI_TurnToVector(const cS3DVector3 &heading, float elapsed)
{
    cS3DVector3 target(heading.x, 0.0f, heading.z);
    Normalize(target);
    cS3DVector3 ownHeading(direction.x, 0.0f, direction.z);
    Normalize(ownHeading);
    cS3DVector3 turn = target.Cross(ownHeading);
    float angle = (float)acos(Clamp_005004A0(target.Dot(ownHeading), -1.0f, 1.0f));
    if (angle > g_minTurn_b0992c_005004A0)
    {
        float limit = elapsed * rollRate;
        controls.roll += Clamp_005004A0(turn.y - controls.roll, -limit, limit);
    }
    float yaw = turn.y;
    if (airplaneState <= kStateOnGround)
    {
        if (turn.y < -0.2f)
            yaw = -0.2f;
        else if (turn.y > 0.2f)
            yaw = 0.2f;
    }
    float limit = elapsed * yawRate;
    controls.yaw += Clamp_005004A0(yaw - controls.yaw, -limit, limit);
    return angle < g_done_b09930_005004A0;
}
#pragma code_seg()
