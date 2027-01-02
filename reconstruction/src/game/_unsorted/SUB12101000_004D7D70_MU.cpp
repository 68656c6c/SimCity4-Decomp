#include "SC4ViewUtilities.h"
#include "cS3DVector3.h"
struct Msg_4d7_004D7D70 { unsigned id; int handled; int x; int y; };
struct Box_4d7_004D7D70 { cS3DVector3 mn, mx; };
struct Mdl_4d7_004D7D70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void GetBounds(cS3DVector3*, cS3DVector3*); };
struct Obj_4d7_004D7D70 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Mdl_4d7_004D7D70* GetModel(); };
extern SC4ViewUtilities* DAT_00b43dd8_004D7D70;
struct C_4d7_004D7D70 { int pad0; int m4; Obj_4d7_004D7D70* m8; bool DoMessage(Msg_4d7_004D7D70* m); };
#pragma code_seg(".text$004D7D70")
bool C_4d7_004D7D70::DoMessage(Msg_4d7_004D7D70* m)
{
    if (m->id == 0xbe10a20 && 3 == m4 && m8)
    {
        Box_4d7_004D7D70 bb;
        m->handled = 1;
        bb.mn.x = 1.0f; bb.mn.y = 1.0f; bb.mn.z = 1.0f;
        bb.mx.x = 0.0f; bb.mx.y = 0.0f; bb.mx.z = 0.0f;
        m8->GetModel()->GetBounds(&bb.mn, &bb.mx);
        cS3DVector3 c;
        c.x = (bb.mx.x + bb.mn.x) * 0.5f;
        c.y = bb.mx.y;
        c.z = (bb.mx.z + bb.mn.z) * 0.5f;
        DAT_00b43dd8_004D7D70->ProjectPointToViewportCoordinates2D(&c.x);
        m->x = (int)c.x;
        m->y = (int)c.y;
    }
    return false;
}
#pragma code_seg()
