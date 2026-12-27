struct cS3DVector3_00561D20 { float x, y, z; };
struct cS3DVector2_00561D20 { float x, z; };
class cISC4LotManager_00561D20;
struct cISC4City_00561D20 {
    virtual void v00_00561D20(); virtual void v01_00561D20(); virtual void v02_00561D20(); virtual void v03_00561D20();
    virtual void v04_00561D20(); virtual void v05_00561D20(); virtual void v06_00561D20(); virtual void v07_00561D20();
    virtual void v08_00561D20(); virtual void v09_00561D20(); virtual void v10_00561D20(); virtual void v11_00561D20();
    virtual void v12_00561D20(); virtual void v13_00561D20(); virtual void v14_00561D20(); virtual void v15_00561D20();
    virtual void v16_00561D20(); virtual void v17_00561D20(); virtual void v18_00561D20(); virtual void v19_00561D20();
    virtual void v20_00561D20(); virtual void v21_00561D20(); virtual void v22_00561D20(); virtual void v23_00561D20();
    virtual void v24_00561D20(); virtual void v25_00561D20(); virtual void v26_00561D20(); virtual void v27_00561D20();
    virtual void v28_00561D20(); virtual void v29_00561D20(); virtual void v30_00561D20(); virtual void v31_00561D20();
    virtual void v32_00561D20();
    virtual cISC4LotManager_00561D20* GetLotManager();                // +0x84
    virtual void v34_00561D20(); virtual void v35_00561D20(); virtual void v36_00561D20(); virtual void v37_00561D20();
    virtual void v38_00561D20(); virtual void v39_00561D20(); virtual void v40_00561D20(); virtual void v41_00561D20();
    virtual void v42_00561D20(); virtual void v43_00561D20(); virtual void v44_00561D20(); virtual void v45_00561D20();
    virtual void v46_00561D20(); virtual void v47_00561D20(); virtual void v48_00561D20(); virtual void v49_00561D20();
    virtual void v50_00561D20(); virtual void v51_00561D20(); virtual void v52_00561D20(); virtual void v53_00561D20();
    virtual void v54_00561D20(); virtual void v55_00561D20(); virtual void v56_00561D20(); virtual void v57_00561D20();
    virtual void v58_00561D20(); virtual void v59_00561D20(); virtual void v60_00561D20(); virtual void v61_00561D20();
    virtual void v62_00561D20(); virtual void v63_00561D20(); virtual void v64_00561D20(); virtual void v65_00561D20();
    virtual void v66_00561D20(); virtual void v67_00561D20(); virtual void v68_00561D20(); virtual void v69_00561D20();
    virtual void v70_00561D20(); virtual void v71_00561D20(); virtual void v72_00561D20(); virtual void v73_00561D20();
    virtual void v74_00561D20(); virtual void v75_00561D20(); virtual void v76_00561D20(); virtual void v77_00561D20();
    virtual void v78_00561D20(); virtual void v79_00561D20(); virtual void v80_00561D20(); virtual void v81_00561D20();
    virtual void v82_00561D20(); virtual void v83_00561D20(); virtual void v84_00561D20(); virtual void v85_00561D20();
    virtual void v86_00561D20(); virtual void v87_00561D20(); virtual void v88_00561D20(); virtual void v89_00561D20();
    virtual void v90_00561D20(); virtual void v91_00561D20(); virtual void v92_00561D20();
    virtual unsigned int CellCountX();          // +0x174
    virtual unsigned int CellCountZ();          // +0x178
};
extern cISC4City_00561D20* g_world_b43cec_00561D20;
// 0x00561A30: false when the cell is outside the city, has water or is taken; asks the lot manager for the lot of the cell
bool __cdecl CanDriveOnCell_00561D20(int x, int z, cISC4LotManager_00561D20* lotManager, unsigned int cellCountX, unsigned int cellCountZ, float worldX, float worldZ);

inline int FloorCell_00561D20(float v)
{
    float f = v * 0.0625f;
    float t = (f - 0.5f) + 12582912.0f;
    int n = *(int*)&t - 0x4b400000;
    if (f == (float)(n + 1))
        n = n + 1;
    return n;
}

struct cSC4Vehicle_00561D20 {
    bool GetPlayerDriveLotIntersection(const cS3DVector3_00561D20* from, const cS3DVector3_00561D20* to, cS3DVector2_00561D20* hit, cS3DVector2_00561D20* normal);
};

#pragma code_seg(".text$00561D20")
bool cSC4Vehicle_00561D20::GetPlayerDriveLotIntersection(const cS3DVector3_00561D20* from, const cS3DVector3_00561D20* to, cS3DVector2_00561D20* hit, cS3DVector2_00561D20* normal)
{
    cISC4LotManager_00561D20* lotManager = g_world_b43cec_00561D20->GetLotManager();
    unsigned int cellCountX = g_world_b43cec_00561D20->CellCountX();
    unsigned int cellCountZ = g_world_b43cec_00561D20->CellCountZ();
    bool result = false;
    int fromCellX = FloorCell_00561D20(from->x);
    int fromCellZ = FloorCell_00561D20(from->z);
    int toCellX = FloorCell_00561D20(to->x);
    int toCellZ = FloorCell_00561D20(to->z);
    if (fromCellX == toCellX && fromCellZ == toCellZ)
        return false;
    float startZ = from->z;
    float startX = from->x;
    if (!CanDriveOnCell_00561D20(fromCellX, fromCellZ, lotManager, cellCountX, cellCountZ, startX, startZ))
        return false;
    if (CanDriveOnCell_00561D20(toCellX, toCellZ, lotManager, cellCountX, cellCountZ, to->x, to->z))
        return false;
    int stepX = 1, edgeX = 0, stepZ = 1, edgeZ = 0;
    if (fromCellX > toCellX) { stepX = -1; edgeX = 1; }
    if (fromCellZ > toCellZ) { stepZ = -1; edgeZ = 1; }
    int x = fromCellX;
    int z = fromCellZ;
    float dx = to->x - from->x;
    float dz = to->z - from->z;
    while (x != toCellX || z != toCellZ) {
        float timeX = 3.4028235e+38f;
        float timeZ = 3.4028235e+38f;
        float hitX, hitZ;
        if (x != toCellX) {
            hitX = (float)((x + edgeX + stepX) * 16);
            timeX = (hitX - from->x) / dx;
            hitZ = timeX * dz + from->z;
        }
        if (z != toCellZ) {
            hitZ = (float)((z + edgeZ + stepZ) * 16);
            timeZ = (hitZ - from->z) / dz;
            hitX = timeZ * dz + from->x;   // the binary multiplies by dz here too, not by dx
        }
        if (timeX < timeZ) {
            x += stepX;
            if (!CanDriveOnCell_00561D20(x, z, lotManager, cellCountX, cellCountZ, hitX, hitZ)) {
                float fromZ = from->z;
                hit->x = hitX;
                hit->z = timeX * dz + fromZ;
                result = true;
                normal->x = (float)-stepX;
                normal->z = 0.0f;
                if (stepX == 1)
                    hit->x -= 0.1f;
                break;
            }
        } else {
            z += stepZ;
            if (!CanDriveOnCell_00561D20(x, z, lotManager, cellCountX, cellCountZ, hitX, hitZ)) {
                hit->x = timeZ * dx + from->x;
                hit->z = hitZ;
                result = true;
                normal->x = 0.0f;
                normal->z = (float)-stepZ;
                if (stepZ == 1)
                    hit->z -= 0.1f;
                break;
            }
        }
    }
    return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
