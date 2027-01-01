#include "cSC4Airplane.h"

struct DP_E_004FC910 { float v[18]; };
struct Grp_E_004FC910 { DP_E_004FC910* GetDriveParams(); };
struct Tmpl_E_004FC910 { char unknown_0x00[0xc]; Grp_E_004FC910* grp; char unknown_0x10[0x50]; DP_E_004FC910* dp; };
#pragma code_seg(".text$004FC910")
void cSC4Airplane::LoadDriveParameters()
{
    Tmpl_E_004FC910* t = reinterpret_cast<Tmpl_E_004FC910 *>(GetAutomataGroup());
    DP_E_004FC910* d;
    if (t != 0 && ((d = t->dp) != 0 || (t->grp != 0 && (d = t->grp->GetDriveParams()) != 0)))
    {
        struct F1_E_004FC910 { float v; };
        struct { float a, b; F1_E_004FC910 c; float g; } L;
        float f;
        f = d->v[0];
        if (f == 0.0f)
        {
            f = 100.0f;
        }
        mass = f;
        f = d->v[1];
        if (f == 0.0f)
        {
            f = 1.0f;
        }
        wingArea = f;
        f = d->v[2] * 1000.0f;
        if (f == 0.0f)
        {
            f = 25.0f;
        }
        takeoffSpeed = f;
        f = d->v[3] * 1000.0f;
        if (f == 0.0f)
        {
            f = 150.0f;
        }
        maxSpeed = f;
        f = d->v[4];
        if (f == 0.0f)
        {
            f = 0.2617994f;
        }
        L.a = f;
        maxPitch = f;
        f = d->v[6];
        if (f == 0.0f)
        {
            f = 0.7853982f;
        }
        L.b = f;
        maxRoll = f;
        f = d->v[8];
        if (f == 0.0f)
        {
            f = 0.5235988f;
        }
        L.c.v = f;
        maxYawRate = f;
        float e = d->v[10];
        if (e == 0.0f)
        {
            e = 10000.0f;
        }
        maxThrust = e;
        f = d->v[12];
        if (f == 0.0f)
        {
            f = 0.4f;
        }
        L.g = f;
        flapFactor = f;
        f = d->v[5];
        if (f == 0.0f)
        {
            f = L.a * 0.25f;
        }
        maxPitchRate = f;
        f = d->v[7];
        if (f == 0.0f)
        {
            f = L.b * 0.5f;
        }
        maxRollRate = f;
        f = d->v[9];
        if (f == 0.0f)
        {
            f = L.c.v * 0.083333336f;
        }
        field_0x264 = f;
        L.c = *(F1_E_004FC910*)&d->v[11];
        if (L.c.v != 0.0f)
        {
            e = L.c.v;
        }
        field_0x268 = e;
        f = d->v[13];
        if (f == 0.0f)
        {
            f = L.g * 0.1f;
        }
        field_0x26c = f;
        f = d->v[14];
        if (f == 0.0f)
        {
            f = 0.5235988f;
        }
        stallAngle = f;
        f = d->v[15];
        if (f == 0.0f)
        {
            f = 0.08f;
        }
        liftAtZero = f;
        f = d->v[16];
        if (f == 0.0f)
        {
            f = 0.68f;
        }
        liftAtStall = f;
        f = d->v[17];
        if (f == 0.0f)
        {
            f = 0.0f;
        }
        liftAtRightAngle = f;
        return;
    }
    mass = 100.0f;
    wingArea = 1.0f;
    takeoffSpeed = 25.0f;
    maxSpeed = 150.0f;
    maxPitch = 0.2617994f;
    maxRoll = 0.7853982f;
    maxYawRate = 0.5235988f;
    maxThrust = 10000.0f;
    flapFactor = 0.4f;
    maxPitchRate = 0.06544985f;
    maxRollRate = 0.39269909f;
    field_0x264 = 0.043633234f;
    field_0x268 = 10000.0f;
    field_0x26c = 0.04f;
    stallAngle = 0.5235988f;
    liftAtZero = 0.08f;
    liftAtStall = 0.68f;
    liftAtRightAngle = 0.0f;
}
#pragma code_seg()

