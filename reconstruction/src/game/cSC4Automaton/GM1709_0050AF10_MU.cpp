#include <math.h>
#include "cSC4Automaton.h"

extern const float DAT_00b09978_0050AF10;
inline cS3DVector3& Normalize(cS3DVector3 &v) { float inv = DAT_00b09978_0050AF10 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; return v; }
#pragma code_seg(".text$0050AF10")
void cSC4Automaton::SetOrientation(const cS3DVector3 &orientation)
{
    if ((occupantFlags & 1) && (occupantFlags & 2))
    {
        MoveTo(0, &orientation);
        return;
    }
    direction = orientation;
    direction = Normalize(direction);
    for (std::vector<cIS3DModelInstanceAnimated *>::iterator it = models.begin(); it != models.end(); ++it)
    {
        PositionModelInstance(*it);
    }
}
#pragma code_seg()
