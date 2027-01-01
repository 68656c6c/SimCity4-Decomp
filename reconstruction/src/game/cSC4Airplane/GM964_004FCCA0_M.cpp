#include "cSC4Airplane.h"

struct QF { float f[0x24]; };
struct RF { QF *Get_0046b4a0(); };
struct PF { char unknown_0x00[0xc]; RF *r; char pad_0x10[0x64 - 0x10]; QF *q; };
#pragma code_seg(".text$004FCCA0")
void cSC4Airplane::LoadPlayerDriveParameters()
{
    PF *pp = reinterpret_cast<PF *>(GetAutomataGroup());
    if (!pp) return;
    QF *q = pp->q;
    if (!q) {
        RF *r = pp->r;
        if (!r) return;
        q = r->Get_0046b4a0();
        if (!q) return;
    }
    float v;
    v = q->f[2] * 1000.0f; if (v == 0.0f) v = maxSpeed; maxSpeed = v;
    v = q->f[24] * 0.01f; if (v == 0.0f) v = throttleRate; throttleRate = v;
    v = q->f[30] * 0.01f; if (v == 0.0f) v = minFlightThrottle; minFlightThrottle = v;
    v = q->f[25] * 0.01f; if (v == 0.0f) v = rollRate; rollRate = v;
    v = q->f[26] * 0.01f; if (v == 0.0f) v = pitchUpRate; pitchUpRate = v;
    v = q->f[27] * 0.01f; if (v == 0.0f) v = pitchDownRate; pitchDownRate = v;
    v = q->f[31] * 0.01f; if (v == 0.0f) v = flapRate; flapRate = v;
    v = q->f[32] * 0.01f; if (v == 0.0f) v = approachFlapRate; approachFlapRate = v;
    v = q->f[33] * 0.01f; if (v == 0.0f) v = approachThrottle; approachThrottle = v;
    v = q->f[34] * 0.01f; if (v == 0.0f) v = approachPitch; approachPitch = v;
    v = q->f[36] * 0.01f; if (v == 0.0f) v = maxTrim; maxTrim = v;
    v = q->f[28] * 0.01f; if (v == 0.0f) v = yawRate; yawRate = v;
    v = q->f[35] * 0.01f; if (v == 0.0f) v = trimRate; trimRate = v;
}
#pragma code_seg()

