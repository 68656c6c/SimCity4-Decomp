// cSC4NetworkTool::InsertRangeConstraintsForCell (006360C0)
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "SC4Rect.h"
#include "cSC4NetworkTool.h"
extern cISC4LotManager *g_lotManager_006360C0;
extern unsigned char g_edgeMasks_006360C0[4];
#pragma code_seg(".text$006360C0")
void cSC4NetworkTool::InsertRangeConstraintsForCell(unsigned long cellKey)
{
    cSC4NetworkCellInfo *cell = GetCellInfo(cellKey);
    if (!cell)
    {
        return;
    }
    if (cell->isRaised)
    {
        cISC4Lot *lot = g_lotManager_006360C0->GetLot(cell->x, cell->z, 0);
        if (!lot)
        {
            return;
        }
        SC4Rect<int32_t> bounds;
        lot->GetBoundingRect(bounds);
        unsigned mask = 0;
        int i;
        for (i = 0; i < 13; i++)
        {
            mask |= cell->edges[i].edges;
        }
        int x = cell->x;
        int z = cell->z;
        if (bounds.Contains(x - 1, z))
            mask &= 0xffffff00;
        if (bounds.Contains(x, z - 1))
            mask &= 0xffff00ff;
        if (bounds.Contains(x + 1, z))
            mask &= 0xff00ffff;
        if (bounds.Contains(x, z + 1))
            mask &= 0x00ffffff;
        mask = (((mask & 0x07070707) + 0x07070707) & 0x08080808) * 0x1020408 >> 0x1b;
        for (i = 0; i < 4; i++)
        {
            networkSatisfier.AddVertexToSolve(cell->vertices[i] + 100000, cell->heights[i]);
            networkSatisfier.InsertFixedVertex(cell->vertices[i] + 100000, cell->heights[i]);
            if (g_edgeMasks_006360C0[i] & (unsigned char)mask)
            {
                networkSatisfier.AddVertexToSolve(cell->vertices[i], cell->heights[i]);
                networkSatisfier.InsertFixedVertex(cell->vertices[i], cell->heights[i]);
            }
        }
        return;
    }
    if (cell->isImmovable)
    {
        for (int i = 0; i < 4; i++)
        {
            networkSatisfier.InsertFixedVertex(cell->vertices[i], cell->heights[i]);
        }
        return;
    }
    for (int i = 0; i < 4; i++)
    {
        if (fixedVertices.find(cell->vertices[i]) != fixedVertices.end())
            networkSatisfier.InsertFixedVertex(cell->vertices[i], cell->heights[i]);
        else
        {
            networkSatisfier.AddVertexToSolve(cell->vertices[i], cell->heights[i]);
            networkSatisfier.InsertRangeConstraint(cell->vertices[i], cell->allowedHeights[i].low, cell->allowedHeights[i].high);
            networkSatisfier.InsertPreferredRangeConstraint(cell->vertices[i], cell->preferredHeights[i].low, cell->preferredHeights[i].high);
            if (cell->isExisting)
                networkSatisfier.InsertPreferredValueConstraint(cell->vertices[i], cell->heights[i]);
        }
    }
}
#pragma code_seg()
