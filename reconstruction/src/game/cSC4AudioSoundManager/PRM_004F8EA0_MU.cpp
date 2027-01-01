#include "SC4ViewUtilities.h"
#include "cS3DVector3.h"

extern SC4ViewUtilities *DAT_00b43dd8_004F8EA0;
struct G133T_004F8EA0_004F8EA0 { void Update(); void G133F_004f8920_004F8EA0(cS3DVector3 *toTarget, cS3DVector3 *position); };
#pragma code_seg(".text$004F8EA0")
void G133T_004F8EA0_004F8EA0::Update()
{
    SC4ViewUtilities *o = DAT_00b43dd8_004F8EA0;
    if (o)
    {
        cS3DVector3 target = o->target;
        cS3DVector3 position = o->position;
        cS3DVector3 toTarget = target - position;
        G133F_004f8920_004F8EA0(&toTarget, &position);
    }
}
#pragma code_seg()
