#include "cSC4TrafficAutomaton.h"
#pragma intrinsic(sqrt)

extern const float DAT_00b0a07c_0054EA80;
extern const float DAT_00a9bcd8_54EA80;

#pragma code_seg(".text$0054EA80")
void cSC4TrafficAutomaton::UpdateOrientation(const cS3DVector3 &newPosition, float *newDirection)
{
    cS3DVector3 offset(newPosition.x - position.x, newPosition.y - position.y, newPosition.z - position.z);
    float length = offset.Length();
    cS3DVector3 &result = *reinterpret_cast<cS3DVector3 *>(newDirection);
    if (length <= DAT_00a9bcd8_54EA80) {
        result.y = 0.0f; result.x = 0.0f; result.z = 1.0f;
        return;
    }
    float scale = DAT_00b0a07c_0054EA80 / length; result = offset * scale;
}
#pragma code_seg()
