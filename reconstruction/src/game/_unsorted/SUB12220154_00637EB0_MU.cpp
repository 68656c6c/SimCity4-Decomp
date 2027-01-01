#include <algorithm>
#include <stdlib.h>
#include "cSC4NetworkTool.h"
#pragma intrinsic(abs)

#pragma code_seg(".text$00637EB0")
void cSC4NetworkTool::BreakIntoStraightAndDiagSegments(const SC4Point<uint32_t> &start, SC4Point<uint32_t> &end, int32_t &length, int32_t &straightLength, int32_t &majorDirection, int32_t &minorDirection,
								 int32_t &sideX, int32_t &sideZ, bool snap, int32_t width, int32_t networkLength)
{
    int fromX = start.x;
    int fromY = start.y;
    int toX = end.x;
    int toY = end.y;
    unsigned dx = abs(toX - fromX);
    unsigned dy = abs(toY - fromY);
    if (dx == 1 && dy >= 3)
    {
        end.x = start.x;
        dx = 0;
    }
    else if (dy == 1 && dx >= 3)
    {
        end.y = start.y;
        dy = 0;
    }
    else if (dx == dy + 2 && dy > 0)
    {
        end.x += (toX <= fromX ? 1 : -1);
        dx = dy + 1;
    }
    else if (dy == dx + 2 && dx > 0)
    {
        end.y += (toY <= fromY ? 1 : -1);
        dy = dx + 1;
    }

    if (placementParams.straightOnly)
    {
        if (dx > dy)
        {
            end.y = start.y;
            dy = 0;
        }
        else
        {
            end.x = start.x;
            dx = 0;
        }
    }
    else if (snap)
    {
        if (dx > dy * 2)
        {
            end.y = start.y;
            dy = 0;
        }
        else if (dy > dx * 2)
        {
            end.x = start.x;
            dx = 0;
        }
        else
        {
            if (dx > dy && width == 1)
            {
                dy = std::min(dx, dy);
                dx = dy + 1;
            }
            else if (dy > dx && width == 1)
            {
                dy = dx + 1;
            }
            else
            {
                dy = std::min(dx, dy);
                dx = dy;
            }
            end.x = start.x + (toX >= fromX ? 1 : -1) * dx;
            end.y = start.y + (toY >= fromY ? 1 : -1) * dy;
        }
    }

    if (dx > dy)
    {
        length = dx + 1;
        sideX = 0;
        sideZ = 1;
    }
    else
    {
        length = dy + 1;
        sideX = 1;
        sideZ = 0;
    }
    majorDirection = 4;
    minorDirection = 4;
    if (dx > dy)
        majorDirection = toX <= fromX ? 0 : 4;
    else
        majorDirection = toY > fromY ? 6 : 2;
    if (toX > fromX)
        minorDirection = toY > fromY ? 5 : 3;
    else
        minorDirection = toY > fromY ? 7 : 1;

    if (dx == 0)
    {
        straightLength = dy + 1;
        return;
    }
    if (dy == 0)
    {
        straightLength = dx + 1;
        return;
    }
    straightLength = abs((int)(dx - dy));
    if (networkLength == 1 && straightLength == 1 && length > 1)
        straightLength = 0;
}
#pragma code_seg()
