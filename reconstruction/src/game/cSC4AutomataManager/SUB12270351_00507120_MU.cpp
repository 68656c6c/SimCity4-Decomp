#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4AutomataManager.h"

extern cISC4City * g_city_00507120;
extern float gDefaultCoordinate_00507120;   // 0x00B21BA4
extern float gScale_00507120;   // 0x00B09978
#pragma code_seg(".text$00507120")
bool cSC4AutomataManager::TranslateDispatchLocation(const tDispatchLocation &location, cS3DVector3 &out)
{
    bool ok = true;
    switch (location.type) {
    case 0:
        if (location.occupant)
            location.occupant->GetPosition(&out);
        else
            ok = false;
        break;
    case 1:
        out.x = location.position.x;
        out.y = location.position.y;
        out.z = location.position.z;
        break;
    case 2:
        g_city_00507120->CellCenterToPosition(location.cell.x, location.cell.z, out[0], out[2]);
        out[1] = trafficNetwork->GetRoadAltitude(out[0], out[2]);
        break;
    case 3: {
        cS3DVector3 a(gDefaultCoordinate_00507120, gDefaultCoordinate_00507120, gDefaultCoordinate_00507120);
        cS3DVector3 b(gDefaultCoordinate_00507120, gDefaultCoordinate_00507120, gDefaultCoordinate_00507120);
        g_city_00507120->CellCenterToPosition(location.cells.x1, location.cells.z1, a[0], a[2]);
        g_city_00507120->CellCenterToPosition(location.cells.x2, location.cells.z2, b[0], b[2]);
        out = a + (b - a) * (gScale_00507120 * 0.5f);
        out[1] = trafficNetwork->GetRoadAltitude(out[0], out[2]);
        break;
    }
    default:
        ok = false;
    }
    return ok;
}
#pragma code_seg()
