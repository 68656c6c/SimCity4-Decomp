#include <list>
#include <utility>
#include "cSC4SimGridUint16.h"
#include "cSTESurfaceWater.h"

#pragma code_seg(".text$0073E630")
void cSTESurfaceWater::FloodFillBodyOfWater(int32_t x, int32_t z, uint16_t bodyOfWater)
{
    std::list<std::pair<int, int> > open;
    open.push_back(std::pair<int, int>(x, z));
    int maxX = bodyOfWaterMap->GetCellCountX() - 1;
    int maxZ = bodyOfWaterMap->GetCellCountZ() - 1;
    for (std::list<std::pair<int, int> >::iterator it = open.begin(); it != open.end(); ++it) {
        int cellZ = (*it).second;
        int cellX = (*it).first;
        if (bodyOfWaterMap->GetCellValue(cellX, cellZ) == 0 && IsNavigable(cellX, cellZ, 0, 0)) {
            bodyOfWaterMap->SetCellValue(cellX, cellZ, bodyOfWater);
            if (cellX > 0) open.push_back(std::pair<int, int>(cellX - 1, cellZ));
            if (cellX < maxX) open.push_back(std::pair<int, int>(cellX + 1, cellZ));
            if (cellZ > 0) open.push_back(std::pair<int, int>(cellX, cellZ - 1));
            if (cellZ < maxZ) open.push_back(std::pair<int, int>(cellX, cellZ + 1));
        }
    }
}
#pragma code_seg()
