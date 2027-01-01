#include <algorithm>
#include "cRZRect.h"
#include "cS3DVector3.h"
#include "cISTETerrain.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4NetworkTool.h"

#pragma code_seg(".text$00628390")
cISC4NetworkOccupant *cSC4NetworkTool::InsertTunnelPiece(uint8_t direction, uint8_t piece, cSC4NetworkCellInfo *cell)
{
    cRZAutoRefCount<cISC4NetworkOccupant> occupant;
    if (placementParams.tunnelExemplars.empty())
        return 0;
    float vertices[4][3];
    CreateNetworkOccupant(cell, occupant.AsPPObj(), vertices, 0x8a4bd52b);
    occupant->ClearNetworkFlag(0x2000000);
    occupant->ClearNetworkFlag(0x4000000);
    occupant->ClearNetworkFlag(0x4000);
    occupant->SetNetworkFlag(0x10000000);
    cS3DVector3 offset;
    offset.x = offset.y = offset.z = 0.0f;
    SetExemplarForOccupant(occupant, placementParams.tunnelExemplars[piece], &offset.x, (unsigned char)(placementParams.tunnelRotations[piece] + direction) & 3, 0);
    ClearNetworkOccsFromCell(cell->x, cell->z, networkFilter);
    if (occupantManager)
        cell->isInserted = occupantManager->InsertOccupant(occupant->AsOccupant(), insertOptions);

    int first = (-1 - direction) & 3;
    int second = (first + 1) & 3;
    float height = placementParams.tunnelHeights[piece];
    cell->heights[first] += height;
    cell->heights[second] += height;

    unsigned secondVertex = cell->vertices[second];
    int minX = std::min<int>(cell->vertices[first] % vertexCountX, secondVertex % vertexCountX);
    int maxX = std::max<int>(cell->vertices[first] % vertexCountX, secondVertex % vertexCountX);
    int minZ = std::min<int>(cell->vertices[first] / vertexCountZ, secondVertex / vertexCountZ);
    int maxZ = std::max<int>(cell->vertices[first] / vertexCountZ, secondVertex / vertexCountZ);
    for (int i = 0; i < 4; i++)
        terrain->SetAltitude(cell->vertices[i], cell->heights[i]);

    unsigned beyondFirst = cell->vertices[first] * 2 - cell->vertices[(first - 1) & 3];
    unsigned beyondSecond = cell->vertices[second] * 2 - cell->vertices[(second + 1) & 3];
    if (terrain->GetAltitude(beyondFirst) < cell->heights[first])
    {
        terrain->SetAltitude(beyondFirst, cell->heights[first]);
        minX = std::min<int>(minX, beyondFirst % vertexCountX);
        maxX = std::max<int>(maxX, beyondFirst % vertexCountX);
        minZ = std::min<int>(minZ, beyondFirst / vertexCountZ);
        maxZ = std::max<int>(maxZ, beyondFirst / vertexCountZ);
    }
    if (terrain->GetAltitude(beyondSecond) < cell->heights[second])
    {
        terrain->SetAltitude(beyondSecond, cell->heights[second]);
        minX = std::min<int>(minX, beyondSecond % vertexCountX);
        maxX = std::max<int>(maxX, beyondSecond % vertexCountX);
        minZ = std::min<int>(minZ, beyondSecond / vertexCountZ);
        maxZ = std::max<int>(maxZ, beyondSecond / vertexCountZ);
    }
    cRZRect area;
    area.left = minX;
    area.top = minZ;
    area.right = maxX;
    area.bottom = maxZ;
    terrain->BeginLongTerrainOperation();
    terrain->RedisplayTerrain(1, 1, reinterpret_cast<const SC4Rect<int32_t> &>(area), 6);
    terrain->EndLongTerrainOperation();
    return occupant;
}
#pragma code_seg()
