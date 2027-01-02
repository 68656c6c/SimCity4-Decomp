#include <math.h>
#include <vector>
#include "cSC4PowerPoleOccupant.h"

extern const float DAT_00a81054_0064BE50;   // 0.0f
extern float DAT_00b46760, DAT_00b4675c;    // cell size in x and z, sCellWidthX and sCellWidthZ in the Mac builds

// Steps along a line, one cell at a time. The bodies of the two called members are visible
// here: the count and the index stay in registers although the object's address was passed.
class cLineIterator {
public:
    cLineIterator() : count(0), index(0), position(0, 0), step(0, 0) {}
    void SetLine(float startX, float startZ, float dx, float dz, int newCount);   // 0x649820
    void SetEndPoints(float x0, float z0, float x1, float z1);                 // 0x64A4D0
    bool GetNext(SC4Point<unsigned int> &cell)
    {
        if (index < count)
        {
            SC4Point<unsigned int> next((unsigned int)position.x, (unsigned int)position.y);
            cell.x = next.x;
            cell.y = next.y;
            position.x += step.x;
            position.y += step.y;
            ++index;
            return true;
        }
        return false;
    }
private:
    unsigned int count, index;
    SC4Point<float> position, step;
};
// not byte-verified: copy of the integrated 0x649820
inline void cLineIterator::SetLine(float startX, float startZ, float dx, float dz, int newCount)
{
    float lengthX = (float)fabs(dx);
    float lengthZ = (float)fabs(dz);
    if (lengthX > lengthZ) {
        step.x = 1.0f;
        step.y = lengthZ / lengthX;
    } else {
        if (lengthZ == DAT_00a81054_0064BE50)
            step.x = 0.0f;
        else
            step.x = lengthX / lengthZ;
        step.y = 1.0f;
    }
    if (dx < DAT_00a81054_0064BE50)
        step.x = -step.x;
    if (dz < DAT_00a81054_0064BE50)
        step.y = -step.y;
    count = newCount;
    index = 0;
    position.x = startX;
    position.y = startZ;
}
// not byte-verified: copy of the integrated 0x64A4D0
inline void cLineIterator::SetEndPoints(float x0, float z0, float x1, float z1)
{
    float dx = x1 - x0;
    z1 -= z0;
    float lengthZ = (float)fabs(z1);
    float lengthX = (float)fabs(dx);
    const float &longest = (lengthX < lengthZ) ? lengthZ : lengthX;
    SetLine(x0, z0, dx, z1, (int)longest + 1);
}

#pragma code_seg(".text$0064BE50")
bool cSC4PowerPoleOccupant::GetWireCells(int32_t index, std::vector<SC4Point<uint32_t> > &cells)
{
	if (index >= 0 && (uint32_t)index < connections.size())
	{
		tConnection &connection = connections[index];
		if (!connection.ownsWires && connection.pole)
			return connection.pole->GetWireCellsToPole(this, cells);
		cLineIterator line;
		cells.clear();
		line.SetEndPoints(position.x / DAT_00b46760, position.z / DAT_00b4675c, (float)connection.cellX, (float)connection.cellZ);
		SC4Point<uint32_t> cell;
		while (line.GetNext(cell))
			cells.push_back(cell);
		return true;
	}
	return false;
}
#pragma code_seg()
