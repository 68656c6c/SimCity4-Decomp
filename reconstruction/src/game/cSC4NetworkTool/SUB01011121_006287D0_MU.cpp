// cSC4NetworkTool::InsertTunnelPieces
#include <vector>
#include <list>
#include "cISC4NetworkOccupant.h"
#include "cISC4PathInfo.h"
#include "cSC4NetworkTool.h"

struct cCellKey_006287D0
{
    int key;
    cCellKey_006287D0(const SC4Point<uint32_t>& cell) : key((cell.y << 16) + cell.x) {}
    operator int() const { return key; }
};

// One end of a tunnel.
class cSC4NetworkTunnelOccupant_006287D0 : public cISC4NetworkOccupant
{
public:
	void SetOtherEnd(cISC4NetworkOccupant *other);   // 0x00647530
};

extern const float gNetworkOffsets_006287D0[13];                 // 0x00AA83F0, by network type

#pragma code_seg(".text$006287D0")
// Marks the cells of every planned tunnel in the preview or, when placing, inserts the pieces at
// both ends and links each entrance piece to the piece it comes out at.
void cSC4NetworkTool::InsertTunnelPieces(int32_t networkType)
{
    for (std::vector<tTunnel>::iterator tunnel = tunnels.begin(), end = tunnels.end(); tunnel != end; ++tunnel)
    {
        if (tunnel->lastStep >= validStepCount)
            return;
        if (!isPlacing)
        {
            for (int run = tunnel->firstStep; run <= tunnel->lastStep; ++run)
            {
                for (unsigned int i = steps[run].first; i <= steps[run].last; ++i)
                {
                    SC4Point<uint32_t> cell(draggedCells[i]);
                    preview->Erase(reinterpret_cast<const SC4Point<int32_t> &>(cell));
                    preview->AddUntexturedSelection(reinterpret_cast<const SC4Point<int32_t> &>(cell), 0x8000ff00, 0, gNetworkOffsets_006287D0[networkType], 0);
                }
            }
        }
        else
        {
            SC4Point<int32_t> ends[2];
            // each coordinate is read on its own: lastStep is read again here, as in the binary
            ends[0].x = draggedCells[steps[tunnel->firstStep].first].x;
            ends[0].y = draggedCells[steps[tunnel->firstStep].first].y;
            ends[1].x = draggedCells[steps[tunnel->lastStep].first].x;
            ends[1].y = draggedCells[steps[tunnel->lastStep].first].y;
            unsigned char side;
            int reversed;
            if (ends[0].y == ends[1].y)
            {
                side = ends[1].x > ends[0].x ? 1 : 3;
                reversed = ends[1].x < ends[0].x;
            }
            else if (ends[0].x == ends[1].x)
            {
                side = ends[1].y > ends[0].y ? 2 : 0;
                // codegen-only: both arms are the same, so the test changes nothing and the compiler removes it. It is inferred: it only
                // decides that ends[0].x gets edi and ends[0].y gets edx, and nothing in the binary shows the test itself
                if (ends[0].x < 0)
                    reversed = ends[1].y > ends[0].y;
                else
                    reversed = ends[1].y > ends[0].y;
            }
            else
                return;

            int first, last, step, i;
            std::list<cISC4NetworkOccupant*> pieces;
            {
                const tDraggedStep& run = steps[tunnel->firstStep];
                first = run.first; last = run.last;
                int piece = 0; step = 1;
                if (reversed && first < last)
                {
                    int swapped = first;
                    first = last;
                    last = swapped;
                    step = -1;
                }
                for (i = first; i != last + step; i += step)
                {
                    cSC4NetworkCellInfo* cell = GetCellInfo(cCellKey_006287D0(draggedCells[i]));
                    cell->isExisting = true;
                    if (isPlacing)
                        pieces.push_back(InsertTunnelPiece(side, piece++, cell));
                }
            }
            {
                const tDraggedStep& run = steps[tunnel->lastStep];
                first = run.first; last = run.last;
                int piece = 0; step = 1;
                if (!reversed && first < last)
                {
                    int swapped = first;
                    first = last;
                    last = swapped;
                    step = -1;
                }
                for (i = first; i != last + step; i += step)
                {
                    cSC4NetworkCellInfo* cell = GetCellInfo(cCellKey_006287D0(draggedCells[i]));
                    cell->isExisting = true;
                    if (isPlacing)
                    {
                        unsigned char opposite = (side - 2) & 3;
                        cISC4NetworkOccupant* occupant = InsertTunnelPiece(opposite, piece++, cell);
                        cISC4NetworkOccupant* other = pieces.back();
                        pieces.pop_back();
                        cRZAutoRefCount<cSC4NetworkTunnelOccupant_006287D0> otherEnd;
                        cRZAutoRefCount<cSC4NetworkTunnelOccupant_006287D0> thisEnd;
                        if (other->QueryInterface(0x8a4bd52b, otherEnd.AsPPVoid()) && occupant->QueryInterface(0x8a4bd52b, thisEnd.AsPPVoid()))
                        {
                            otherEnd->SetOtherEnd(occupant);
                            thisEnd->SetOtherEnd(other);
                            cISC4PathInfo* sink = otherEnd->GetPathInfo();
                            if (sink)
                                sink->MakeTunnelPaths(otherEnd, thisEnd);
                            sink = thisEnd->GetPathInfo();
                            if (sink)
                                sink->MakeTunnelPaths(thisEnd, otherEnd);
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()
