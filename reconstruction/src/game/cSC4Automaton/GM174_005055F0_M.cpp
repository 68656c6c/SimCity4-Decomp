#include "cSC4Automaton.h"
struct tGravity_005055F0 { float value; tGravity_005055F0(float start) { value = start; } };
#pragma code_seg(".text$005055F0")
bool cSC4Automaton::DoPlopJumpTick(float elapsed)
{
    static tGravity_005055F0 gravity(-5.5555563e-05f);
    if (CheckAutomataFlag(1)) return false;
    tAutomataStatePlopJump *jump = static_cast<tAutomataStatePlopJump *>(GetState());
    cS3DVector3 newPosition;
    newPosition.x = position.x; newPosition.y = position.y; newPosition.z = position.z;
    newPosition.y = elapsed * jump->fallSpeed + newPosition.y;
    if (newPosition.y < jump->groundHeight) {
        newPosition.y = jump->groundHeight;
    } else {
        jump->fallSpeed = gravity.value * elapsed + jump->fallSpeed;
    }
    MoveTo(&newPosition, 0);
    return true;
}
#pragma code_seg()
