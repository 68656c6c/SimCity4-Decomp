#include "cSC4Watercraft.h"

extern "C" double __cdecl tan(double);
extern "C" double __cdecl atan(double);
#pragma intrinsic(tan, atan)

#pragma code_seg(".text$00567080")
float cSC4Watercraft::AccelerationFunction(const float &throttle)
{
    static float negativeRange = -(*(float *)0xb0a14c * 0.5f);
    static float positiveScale = (float)tan(*(float *)0xb0a14c * 1.5707964f);
    static float negativeScale = (float)atan(negativeRange * 1.5707964f);
    float low = minThrottle;
    float high;
    high = maxThrottle;
    float result;
    float value = throttle;
    if (value < low)
    {
        result = low;
    }
    else
    {
        if (value > high)
        {
            result = high;
        }
        else
        {
            result = value;
        }
    }
    if (result > 0.0f)
    {
        result *= *(float *)0xb0a14c;
        result /= maxThrottle;
    }
    else
    {
        result *= negativeRange;
        result /= minThrottle;
    }
    result = result * 1.5707964f;
    result = driveDirection == kDriveForward ? (float)tan(result) : (float)atan(result);
    if (result > 0.0f)
    {
        result *= maxSpeed;
        result /= positiveScale;
    }
    else
    {
        result *= minSpeed;
        result /= negativeScale;
    }
    float maximum = maxSpeed;
    float minimum = minSpeed;
    if (result < minimum)
    {
        return minimum;
    }
    if (result > maximum)
    {
        return maximum;
    }
    else
    {
        return result;
    }
}
#pragma code_seg()
