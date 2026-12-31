#include <math.h>
#include "cISC4PathInfo.h"

#pragma code_seg(".text$0053D280")
void ComputePathLength(cISC4PathInfo::tPath *path)
{
    float length = 0.0f;
    const cS3DVector3 *point = path->points.begin();
    const cS3DVector3 *previous = point++;
    while (point != path->points.end())
    {
        length += (*point - *previous).Length();
        previous = point++;
    }
    path->length = length;
}
#pragma code_seg()
