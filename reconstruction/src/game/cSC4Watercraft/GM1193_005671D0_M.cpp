#include "cSC4Watercraft.h"

extern "C" double __cdecl tan(double);
extern "C" double __cdecl atan(double);
#pragma intrinsic(tan, atan)

#pragma code_seg(".text$005671D0")
float cSC4Watercraft::AccelerationFunctionInverse(const float &forSpeed)
{
    static float negativeRange = -(*(float *)0xb0a150 * 0.5f);
    static float positiveScale = (float)tan(*(float *)0xb0a150 * 1.5707964f);
    static float negativeScale = (float)tan(negativeRange * 1.5707964f);
    float low = minSpeed;
    float high = maxSpeed;
    float value = forSpeed;
    float result;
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
        result *= positiveScale;
        result /= maxSpeed;
    }
    else
    {
        result *= negativeScale;
        result /= minSpeed;
    }
    result = (float)atan(result);
    result = result * 0.63661975f;
    if (result > 0.0f)
    {
        result *= maxThrottle;
        result /= *(float *)0xb0a150;
    }
    else
    {
        result *= minThrottle;
        result /= negativeRange;
    }
    float maximum = maxThrottle;
    float minimum = minThrottle;
    if (result < minimum)
    {
        return minimum;
    }
    if (result > maximum)
    {
        return maximum;
    }
    return result;
}
#pragma code_seg()
