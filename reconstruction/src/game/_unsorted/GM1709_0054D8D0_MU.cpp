// 0054D8D0: the dot product is written d.x*p.x + p.y*d.y + d.z*p.z (operand order inside the middle product decides sum order)
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054D8D0")
int32_t cSC4TrafficAutomaton::GetEdgeFromVector(cISC4NetworkOccupant *occupant, const cS3DVector3 &vector, uint8_t &edge, bool onlyConnected)
{
    cS3DVector3 directions[4];
    directions[0] = cS3DVector3(-1.0f, 0.0f, 0.0f);
    directions[1] = cS3DVector3(0.0f, 0.0f, -1.0f);
    directions[2] = cS3DVector3(1.0f, 0.0f, 0.0f);
    directions[3] = cS3DVector3(0.0f, 0.0f, 1.0f);
    float best = -2.0f;
    edge = 0xff;
    for (uint8_t i = 0; i < 4; i++)
    {
        float cosine = directions[i].x * vector.x + vector.y * directions[i].y + directions[i].z * vector.z;
        if (cosine > best && (!onlyConnected || occupant->PathConnectionExists((pathKey >> 24) & 0xf, 0xff, i)))
        {
            edge = i;
            best = cosine;
        }
    }
    if (edge != 0xff && best >= 0.6f)
        return 1;
    return 0;
}
#pragma code_seg()
