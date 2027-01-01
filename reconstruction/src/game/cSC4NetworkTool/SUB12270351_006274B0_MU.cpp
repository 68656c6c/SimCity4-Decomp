#include "cSC4NetworkTool.h"

#pragma code_seg(".text$006274B0")
void cSC4NetworkTool::CopyTunnelElevationConstraintsIntoCellInfo(std::vector<tImmovablePortion> &portions)
{
    for (std::vector<tTunnel>::iterator it = tunnels.begin(), e = tunnels.end(); it != e; ++it)
    {
        if (it->lastStep >= validStepCount)
            break;
        tImmovablePortion portion;
        portion.firstStep = it->firstStep;
        portion.lastStep = it->lastStep;
        portion.startHeight = it->startAltitude;
        portion.endHeight = it->endAltitude;
        portions.push_back(portion);
        unsigned long t;
        for (t = steps[it->firstStep].first; t <= steps[it->firstStep].last; t++)
        {
            unsigned long key = (draggedCells[t].y << 16) + draggedCells[t].x;
            float h = it->startAltitude;
            cSC4NetworkCellInfo* cell = GetCellInfo(key);
            for (int i = 0; i < 4; i++)
            {
                cell->allowedHeights[i].high = h;
                cell->allowedHeights[i].low = h;
                cell->heights[i] = h;
            }
        }
        for (t = steps[it->lastStep].first; t <= steps[it->lastStep].last; t++)
        {
            unsigned long key = (draggedCells[t].y << 16) + draggedCells[t].x;
            float h = it->endAltitude;
            cSC4NetworkCellInfo* cell = GetCellInfo(key);
            for (int i = 0; i < 4; i++)
            {
                cell->allowedHeights[i].high = h;
                cell->allowedHeights[i].low = h;
                cell->heights[i] = h;
            }
        }
    }
}
#pragma code_seg()
