#include "cSC4Helicopter.h"

#pragma code_seg(".text$005346D0")
void cSC4Helicopter::CalculateEnginePower(HELI_DATA *data, float elapsed)
{
    HELI_TYPE_DATA *type = data->type;
    float speed;
    if (data->engineRuns == 0)
    {
        speed = data->rotorSpeed - elapsed * 100.0f;
    }
    else
    {
        if (!(data->rotorSpeed < 400.0f))
        {
            goto skip;
        }
        speed = elapsed * 100.0f + data->rotorSpeed;
    }
    if (speed < 0.0f)
    {
        speed = 0.0f;
    }
    else
    {
        if (speed > 400.0f)
        {
            speed = 400.0f;
        }
    }
    float *rotorSpeed = &data->rotorSpeed;
    *rotorSpeed = speed;
    skip:
    control->throttle = (control->lift + 100.0f) * 0.005f;
    control->enginePower = 0.0f;
    if (data->engineRuns == 1)
    {
        float share = data->rotorSpeed * 0.0025f;
        if (share < 0.0f)
        {
            share = 0.0f;
        }
        else
        {
            if (share > 1.0f)
            {
                share = 1.0f;
            }
        }
        control->enginePower = control->throttle * type->power * share;
    }

    HELI_CONTROL *pilot;
    float force;
    if (data->engineRuns == 1)
    {
        force = data->movement.velocity.y * 0.018f;
        force *= data->movement.velocity.y;
        force *= data->movement.mass;
        pilot = control;
        if (!(data->movement.velocity.y < 0.0f))
        {
            pilot->enginePower = pilot->enginePower - force * 4.0f;
            return;
        }
    }
    else
    {
        force = data->movement.velocity.y * 0.02352f;
        force *= data->movement.velocity.y;
        force *= data->movement.mass;
        if (data->pitch < 0.0f && data->movement.speed > 10.0f)
        {
            force = force * control->throttle * 4.0f;
        }
        else
        {
            float limited = control->throttle;
            if (limited < 0.0f) limited = 0.0f;
            else if (limited > 1.0f) limited = 1.0f;
            control->throttle = limited;
            force = (1.0f - control->throttle) * force;
        }
        pilot = control;
    }
    pilot->enginePower = force + pilot->enginePower;
}

#pragma code_seg()
