#include "cSC4NetworkTool.h"

extern int g_aa8a08_00633A60[];
extern int g_aa89f8_00633A60[];
#pragma code_seg(".text$00633A60")
bool cSC4NetworkTool::AssignSimpleEdgeSubtypes(cSC4NetworkCellInfo *cell, int32_t networkType, const std::hash_set<unsigned long> &cells, bool apply)
{
    cSC4TileNeighborhoodCompact *edges = &cell->edges[networkType];
    int straight[4];
    int diag[4];
    int ns;
    int nd;
    edges->GetStraightAndDiagonalEdges(straight, diag, &ns, &nd);
    if (ns != 0 && nd != 0) {
        bool extending[4];
        MarkExtendingDiagonalEdges(*cell, extending, networkType);
        for (int i = 0; i < nd; i++) {
            if (!extending[diag[i]]) {
                unsigned long key = ((g_aa8a08_00633A60[diag[i]] + cell->z) << 16) + g_aa89f8_00633A60[diag[i]] + cell->x;
                cSC4NetworkCellInfo *neighbor = GetCellInfo(key);
                if (neighbor) {
                    bool simple = IsSimpleDiagonalNetwork(*neighbor, networkType) != 0;
                    if (apply) {
                        if (cell->isImmovable && simple) return false;
                        edges->SetEdgeTypeMinor(diag[i], simple);
                        if (!simple) edges->SetEdgeTypeMajor(diag[i], 2);
                        cell->RecomputeEdgesFromAllTypes();
                    }
                    if (cells.find(key) != cells.end()) {
                        int opposite = (diag[i] - 2) & 3;
                        cSC4TileNeighborhoodCompact *neighborEdges = &neighbor->edges[networkType];
                        neighborEdges->SetEdgeTypeMinor(opposite, simple);
                        if (!simple) neighborEdges->SetEdgeTypeMajor(opposite, 2);
                        neighbor->RecomputeEdgesFromAllTypes();
                    } else if (simple && neighbor->isImmovable) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
