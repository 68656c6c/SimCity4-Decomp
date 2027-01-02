#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
struct CellPos_004AF000 { int x, z; };
struct GCell_004AF000 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual bool Accepts(int); };
extern float gGInit_004AF000;
inline float GClamp_004AF000(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
struct GGrid_004AF000 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual GCell_004AF000** At(int x, int z);
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual float Height(float x, float z);
    bool ConstrainPointToNetworkTile(cS3DVector3* pos, int arg);
};
#pragma code_seg(".text$004AF000")
bool GGrid_004AF000::ConstrainPointToNetworkTile(cS3DVector3* pos, int arg)
{
    cS3DVector3 best(gGInit_004AF000, gGInit_004AF000, gGInit_004AF000);
    float minD = 3.4028235e38f;
    GCell_004AF000** found = 0;
    int cx = (int)(pos->x * 0.0625f);
    int cz = (int)(pos->z * 0.0625f);
    GCell_004AF000** c = At(cx, cz);
    if (c && *c && (*c)->Accepts(arg))
        return true;
    CellPos_004AF000 cell;
    for (cell.z = cz - 2; cell.z <= cz + 2; cell.z++)
    {
        for (cell.x = cx - 2; cell.x <= cx + 2; cell.x++)
        {
            GCell_004AF000** p = At(cell.x, cell.z);
            if (p && *p && (*p)->Accepts(arg))
            {
                cS3DVector3 n;
                n.x = GClamp_004AF000(pos->x, (float)(cell.x * 16), (float)(cell.x * 16 + 16));
                n.y = pos->y;
                n.z = GClamp_004AF000(pos->z, (float)(cell.z * 16), (float)(cell.z * 16 + 16));
                float dx = pos->x - n.x;
                float dy = pos->y - n.y;
                float dz = pos->z - n.z;
                float d = (float)sqrt(dz * dz + dy * dy + dx * dx);
                if (d < minD)
                {
                    minD = d;
                    best = n;
                    found = p;
                }
            }
        }
    }
    if (found)
    {
        *pos = best;
        (*pos)[1] = Height((*pos)[0], (*pos)[2]);
    }
    return found != 0;
}
#pragma code_seg()
