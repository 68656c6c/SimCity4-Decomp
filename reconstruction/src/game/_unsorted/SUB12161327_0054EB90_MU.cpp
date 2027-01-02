#include "cSC4TrafficAutomaton.h"

extern cISC4TrafficNetworkMap *DAT_00b43d54_0054EB90;

#pragma code_seg(".text$0054EB90")
bool cSC4TrafficAutomaton::GetStopPoint(cS3DVector3 &point)
{
    bool found = false;
    cISC4PathInfo *paths = pathInfo;
    if (paths)
    {
        int32_t pathType = (uint8_t)(pathKey >> 24) & 0xf;
        uint8_t entryEdge = (uint8_t)((pathKey >> 8) & 0xff);
        uint8_t exitEdge = (uint8_t)(pathKey & 0xff);
        found = paths->GetStopPoint(point, pathType, entryEdge, 0xff, 0);
        if (!found)
        {
            cISC4TrafficNetworkMap *network = DAT_00b43d54_0054EB90;
            cISC4NetworkOccupant *occupant = networkOccupant;
            cISC4TrafficNetworkMap::TileInfo *tile = network->GetTileInfoAtNeighborEdge(occupant, exitEdge, true, pathType);
            if (tile && tile->occupant)
            {
                cISC4PathInfo *nextPaths = tile->occupant->GetPathInfo();
                if (nextPaths)
                {
                    found = nextPaths->GetStopPoint(point, pathType, (exitEdge + 2) % 4, 0xff, 0);
                }
            }
        }
    }
    return found;
}
#pragma code_seg()
