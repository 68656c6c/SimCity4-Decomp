#include <float.h>
#include <math.h>
#pragma intrinsic(fabs)
struct cS3DVector3_0055C030 {
    float x, y, z;
    cS3DVector3_0055C030() {}
    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }
    cS3DVector3_0055C030(const cS3DVector3_0055C030 &o) : x(o[0]), y(o[1]), z(o[2]) {}
    cS3DVector3_0055C030 &operator=(const cS3DVector3_0055C030 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
};
struct cISC4PathInfo_0055C030 {
    virtual void vfn_0x00_0055C030(); virtual void vfn_0x04_0055C030(); virtual void vfn_0x08_0055C030(); virtual void vfn_0x0c_0055C030(); virtual void vfn_0x10_0055C030();
    virtual int GetBestPath(int type, unsigned char entryEdge, unsigned char exitEdge, const cS3DVector3_0055C030 &point, unsigned long *key, float *distance);    // +0x14
    virtual void vfn_0x18_0055C030(); virtual void vfn_0x1c_0055C030(); virtual void vfn_0x20_0055C030(); virtual void vfn_0x24_0055C030(); virtual void vfn_0x28_0055C030();
    virtual void vfn_0x2c_0055C030(); virtual void vfn_0x30_0055C030(); virtual void vfn_0x34_0055C030(); virtual void vfn_0x38_0055C030(); virtual void vfn_0x3c_0055C030();
    virtual void vfn_0x40_0055C030(); virtual void vfn_0x44_0055C030(); virtual void vfn_0x48_0055C030(); virtual void vfn_0x4c_0055C030();
    virtual int SnapPointToAnyPath(cS3DVector3_0055C030 &point, int type, unsigned long *keyOut);            // +0x50
};
struct cISC4NetworkOccupant_0055C030 {
    virtual void vfn_0x00_0055C030(); virtual void vfn_0x04_0055C030(); virtual void vfn_0x08_0055C030(); virtual void vfn_0x0c_0055C030(); virtual void vfn_0x10_0055C030();
    virtual void vfn_0x14_0055C030(); virtual void vfn_0x18_0055C030(); virtual void vfn_0x1c_0055C030();
    virtual bool HasNetworkFlag(unsigned type);             // +0x20
    virtual bool HasAnyNetworkFlag(unsigned group);   // +0x24
    virtual void vfn_0x28_0055C030(); virtual void vfn_0x2c_0055C030(); virtual void vfn_0x30_0055C030(); virtual void vfn_0x34_0055C030(); virtual void vfn_0x38_0055C030();
    virtual void vfn_0x3c_0055C030(); virtual void vfn_0x40_0055C030(); virtual void vfn_0x44_0055C030(); virtual void vfn_0x48_0055C030(); virtual void vfn_0x4c_0055C030();
    virtual void vfn_0x50_0055C030(); virtual void vfn_0x54_0055C030(); virtual void vfn_0x58_0055C030(); virtual void vfn_0x5c_0055C030(); virtual void vfn_0x60_0055C030();
    virtual void vfn_0x64_0055C030(); virtual void vfn_0x68_0055C030(); virtual void vfn_0x6c_0055C030(); virtual void vfn_0x70_0055C030(); virtual void vfn_0x74_0055C030();
    virtual void vfn_0x78_0055C030(); virtual void vfn_0x7c_0055C030(); virtual void vfn_0x80_0055C030(); virtual void vfn_0x84_0055C030(); virtual void vfn_0x88_0055C030();
    virtual void vfn_0x8c_0055C030(); virtual void vfn_0x90_0055C030(); virtual void vfn_0x94_0055C030(); virtual void vfn_0x98_0055C030(); virtual void vfn_0x9c_0055C030();
    virtual void vfn_0xa0_0055C030(); virtual void vfn_0xa4_0055C030(); virtual void vfn_0xa8_0055C030(); virtual void vfn_0xac_0055C030(); virtual void vfn_0xb0_0055C030();
    virtual void vfn_0xb4_0055C030(); virtual void vfn_0xb8_0055C030(); virtual void vfn_0xbc_0055C030(); virtual void vfn_0xc0_0055C030();
    virtual cISC4PathInfo_0055C030 *GetPathInfo();                 // +0xc4
    virtual void vfn_0xc8_0055C030(); virtual void vfn_0xcc_0055C030(); virtual void vfn_0xd0_0055C030(); virtual void vfn_0xd4_0055C030(); virtual void vfn_0xd8_0055C030();
    virtual void vfn_0xdc_0055C030();
    virtual float GetAltitude(float x, float z);    // +0xe0
};
struct OccupantRef_0055C030 { cISC4NetworkOccupant_0055C030 *object; OccupantRef_0055C030 &operator=(cISC4NetworkOccupant_0055C030 *occupant); operator cISC4NetworkOccupant_0055C030 *() const { return object; } };
struct Terrain_0055C030 {
    virtual void vfn_0x00_0055C030(); virtual void vfn_0x04_0055C030(); virtual void vfn_0x08_0055C030(); virtual void vfn_0x0c_0055C030(); virtual void vfn_0x10_0055C030();
    virtual void vfn_0x14_0055C030(); virtual void vfn_0x18_0055C030(); virtual void vfn_0x1c_0055C030(); virtual void vfn_0x20_0055C030(); virtual void vfn_0x24_0055C030();
    virtual void vfn_0x28_0055C030(); virtual void vfn_0x2c_0055C030(); virtual void vfn_0x30_0055C030();
    virtual float GetAltitude(float x, float z);    // +0x34
};
struct cISC4City_0055C030 {
    virtual void vfn_0x00_0055C030(); virtual void vfn_0x04_0055C030(); virtual void vfn_0x08_0055C030(); virtual void vfn_0x0c_0055C030(); virtual void vfn_0x10_0055C030();
    virtual void vfn_0x14_0055C030(); virtual void vfn_0x18_0055C030(); virtual void vfn_0x1c_0055C030(); virtual void vfn_0x20_0055C030(); virtual void vfn_0x24_0055C030();
    virtual void vfn_0x28_0055C030(); virtual void vfn_0x2c_0055C030(); virtual void vfn_0x30_0055C030(); virtual void vfn_0x34_0055C030(); virtual void vfn_0x38_0055C030();
    virtual void vfn_0x3c_0055C030(); virtual void vfn_0x40_0055C030(); virtual void vfn_0x44_0055C030(); virtual void vfn_0x48_0055C030(); virtual void vfn_0x4c_0055C030();
    virtual void vfn_0x50_0055C030(); virtual void vfn_0x54_0055C030(); virtual void vfn_0x58_0055C030(); virtual void vfn_0x5c_0055C030(); virtual void vfn_0x60_0055C030();
    virtual void vfn_0x64_0055C030(); virtual void vfn_0x68_0055C030(); virtual void vfn_0x6c_0055C030(); virtual void vfn_0x70_0055C030(); virtual void vfn_0x74_0055C030();
    virtual void vfn_0x78_0055C030(); virtual void vfn_0x7c_0055C030(); virtual void vfn_0x80_0055C030(); virtual void vfn_0x84_0055C030(); virtual void vfn_0x88_0055C030();
    virtual void vfn_0x8c_0055C030(); virtual void vfn_0x90_0055C030(); virtual void vfn_0x94_0055C030(); virtual void vfn_0x98_0055C030(); virtual void vfn_0x9c_0055C030();
    virtual void vfn_0xa0_0055C030(); virtual void vfn_0xa4_0055C030(); virtual void vfn_0xa8_0055C030(); virtual void vfn_0xac_0055C030(); virtual void vfn_0xb0_0055C030();
    virtual void vfn_0xb4_0055C030(); virtual void vfn_0xb8_0055C030(); virtual void vfn_0xbc_0055C030(); virtual void vfn_0xc0_0055C030(); virtual void vfn_0xc4_0055C030();
    virtual void vfn_0xc8_0055C030(); virtual void vfn_0xcc_0055C030(); virtual void vfn_0xd0_0055C030(); virtual void vfn_0xd4_0055C030(); virtual void vfn_0xd8_0055C030();
    virtual void vfn_0xdc_0055C030(); virtual void vfn_0xe0_0055C030(); virtual void vfn_0xe4_0055C030(); virtual void vfn_0xe8_0055C030(); virtual void vfn_0xec_0055C030();
    virtual void vfn_0xf0_0055C030(); virtual void vfn_0xf4_0055C030(); virtual void vfn_0xf8_0055C030(); virtual void vfn_0xfc_0055C030(); virtual void vfn_0x100_0055C030();
    virtual void vfn_0x104_0055C030(); virtual void vfn_0x108_0055C030(); virtual void vfn_0x10c_0055C030(); virtual void vfn_0x110_0055C030(); virtual void vfn_0x114_0055C030();
    virtual void vfn_0x118_0055C030(); virtual void vfn_0x11c_0055C030(); virtual void vfn_0x120_0055C030(); virtual void vfn_0x124_0055C030(); virtual void vfn_0x128_0055C030();
    virtual void vfn_0x12c_0055C030(); virtual void vfn_0x130_0055C030(); virtual void vfn_0x134_0055C030(); virtual void vfn_0x138_0055C030(); virtual void vfn_0x13c_0055C030();
    virtual void vfn_0x140_0055C030(); virtual void vfn_0x144_0055C030(); virtual void vfn_0x148_0055C030(); virtual void vfn_0x14c_0055C030();
    virtual Terrain_0055C030 *GetTerrain();                  // +0x150
    virtual void vfn_0x154_0055C030(); virtual void vfn_0x158_0055C030(); virtual void vfn_0x15c_0055C030(); virtual void vfn_0x160_0055C030(); virtual void vfn_0x164_0055C030();
    virtual void vfn_0x168_0055C030(); virtual void vfn_0x16c_0055C030(); virtual void vfn_0x170_0055C030(); virtual void vfn_0x174_0055C030(); virtual void vfn_0x178_0055C030();
    virtual void vfn_0x17c_0055C030(); virtual void vfn_0x180_0055C030(); virtual void vfn_0x184_0055C030();
    virtual bool LocationIsInBounds(float x, float z);        // +0x188
};
struct OccupantNode_0055C030 { cISC4NetworkOccupant_0055C030 *occupant; char pad_0x04[0x54 - 0x04]; OccupantNode_0055C030 *next; };
struct cISC4TrafficNetwork_0055C030 {
    virtual void vfn_0x00_0055C030(); virtual void vfn_0x04_0055C030(); virtual void vfn_0x08_0055C030(); virtual void vfn_0x0c_0055C030(); virtual void vfn_0x10_0055C030();
    virtual void vfn_0x14_0055C030(); virtual void vfn_0x18_0055C030(); virtual void vfn_0x1c_0055C030(); virtual void vfn_0x20_0055C030(); virtual void vfn_0x24_0055C030();
    virtual void vfn_0x28_0055C030(); virtual void vfn_0x2c_0055C030(); virtual void vfn_0x30_0055C030(); virtual void vfn_0x34_0055C030();
    virtual OccupantNode_0055C030 *SafeGetTileInfoAtCell(int cellX, int cellZ);    // +0x38
};
extern cISC4City_0055C030 *DAT_00b43cec_0055C030;
extern cISC4TrafficNetwork_0055C030 *DAT_00b43d54_0055C030;
inline int FastFloor_0055C030(float x)
{
    float t = (x - 0.5f) + 12582912.0f;
    int i = *(int *)&t - 0x4B400000;
    int j = i + 1;
    if (x == (float)j) i = j;
    return i;
}
struct tAutomataStatePlayerDrive_0055C030 {
    char pad_0x00[0x78];
    OccupantRef_0055C030 lastRoad;        // +0x78
    char pad_0x7c[0x228 - 0x7c];
    bool field_0x228;
};
struct cSC4Vehicle_0055C030 {
    char pad_0x00[0x40];
    cS3DVector3_0055C030 position;       // +0x40, as in 0x0055E1F0
    cISC4NetworkOccupant_0055C030 *PlayerDriveGetNetwork(tAutomataStatePlayerDrive_0055C030 *state, bool *onNetwork, const cS3DVector3_0055C030 &position, cS3DVector3_0055C030 *out);
};
#pragma code_seg(".text$0055C030")
cISC4NetworkOccupant_0055C030 *cSC4Vehicle_0055C030::PlayerDriveGetNetwork(tAutomataStatePlayerDrive_0055C030 *state, bool *onNetwork, const cS3DVector3_0055C030 &position, cS3DVector3_0055C030 *out)
{
    cS3DVector3_0055C030 point = position;
    *onNetwork = false;
    if (!DAT_00b43cec_0055C030->LocationIsInBounds(point[0], point[2]))
        return 0;
    cISC4TrafficNetwork_0055C030 *grid = DAT_00b43d54_0055C030;
    int cellX = FastFloor_0055C030(point[0] * 0.0625f);
    int cellZ = FastFloor_0055C030(point[2] * 0.0625f);
    cISC4NetworkOccupant_0055C030 *best = 0;
    float bestHeight = FLT_MAX;
    float ground = DAT_00b43cec_0055C030->GetTerrain()->GetAltitude(point[0], point[2]);
    OccupantNode_0055C030 *node = grid->SafeGetTileInfoAtCell(cellX, cellZ);
    while (node)
    {
        point = position;
        cISC4NetworkOccupant_0055C030 *occupant = node->occupant;
        node = node->next;
        if (occupant && occupant->HasAnyNetworkFlag(0x1f4f))
        {
            cISC4PathInfo_0055C030 *network = occupant->GetPathInfo();
            if (network && network->GetBestPath(1, 0xff, 0xff, this->position, 0, 0))
            {
                float height = occupant->GetAltitude(point[0], point[2]);
                if (network->SnapPointToAnyPath(point, 1, 0) == -1)
                    point[1] = height;
                else if (!occupant->HasAnyNetworkFlag(0x40341004) && fabs(height - position[1]) < (float)fabs(point[1] - position[1]))
                    point[1] = height;
                if (point[1] - 4.0f < position[1] && point[1] < bestHeight)
                {
                    best = occupant;
                    bestHeight = point[1];
                }
            }
        }
    }
    float roadHeight;
    // The arm without an occupant stands first in the source. In the binary it comes behind the 0x80000 arm (0x55c29c), but
    // the scratch registers show the source order: the vtable load of the 0x80000 test (0x55c26e) takes eax and the one of
    // the 0x40341004 test (0x55c2ea) edx. With the arms in the order of the binary these loads take edx and eax (28 rows).
    if (!best)
    {
        if (!state->field_0x228 && ground - 2.0f > position[1] && state->lastRoad)
        {
            best = state->lastRoad;
            roadHeight = best->GetAltitude(point[0], point[2]);
            *onNetwork = true;
        }
        else
            roadHeight = ground;
    }
    else if (best->HasNetworkFlag(0x80000))
    {
        state->lastRoad = best;
        *onNetwork = true;
        roadHeight = bestHeight;
    }
    else if (best->HasAnyNetworkFlag(0x40341004))
    {
        *onNetwork = true;
        roadHeight = bestHeight;
    }
    else
        roadHeight = ground;
    if (out)
    {
        *out = position;
        // operator[] as in the rest of the class (0x0055E1F0); with out->y the store stands one row early (0x55c321, 2 rows)
        (*out)[1] = roadHeight;
    }
    return best;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
