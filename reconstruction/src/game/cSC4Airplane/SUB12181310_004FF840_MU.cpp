#include <math.h>
#pragma intrinsic(sin, cos, sqrt, fabs)
#include "cS3DTransform.h"
#include "cSC4Airplane.h"

extern float DAT_00b098f4_004FF840;
inline float LengthSq(const cS3DVector3 &v) { return v.x * v.x + (v.y * v.y + v.z * v.z); }
inline void SetLength(cS3DVector3 &v, float len)
{
        float l2 = LengthSq(v);
        if (l2 > 0.0f) {
            float s = len / (float)sqrt(l2);
            v.x *= s; v.y *= s; v.z *= s;
        }
    }
#pragma code_seg(".text$004FF840")
float cSC4Airplane::CalculateClimbSlope()
{
    float a = maxPitch;
    cS3DVector3 dir(0.0f, (float)sin(a), (float)cos(a));
    Controls input;
    input.pitch = 1.0f;
    input.roll = 0.0f;
    input.yaw = 0.0f;
    input.throttle = 1.0f;
    input.flaps = 1.0f;
    input.trim = 0.0f;
    bool done = false;
    int i = 100;
    cS3DVector3 p = dir * takeoffSpeed;
    do {
        if (--i < 0) break;
        cS3DVector3 force = CalculateForces(p, dir, input);
        cS3DVector3 acc = force * (DAT_00b098f4_004FF840 / mass);
        cS3DVector3 n = acc * 0.1f + p;
        float len = (float)sqrt(LengthSq(n));
        if (len < 0.0001f)
            SetLength(n, 0.0f);
        else if (len > maxSpeed)
            SetLength(n, maxSpeed);
        if (fabs(n.y - p.y) < 0.05f)
            done = true;
        cS3DTransform xf;
        UpdateOrientation(p, dir, input, xf, 0.1f);
        p = n;
    } while (!done);
    return (float)fabs(p.y / p.z);
}
#pragma code_seg()
