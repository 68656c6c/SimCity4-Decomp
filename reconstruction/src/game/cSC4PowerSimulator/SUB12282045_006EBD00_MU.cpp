#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4SimGrid.h"
#include "cRZMessage2Standard.h"
#include "cRZRect.h"
#include "cSC4PowerSimulator.h"

// walks the cells of an area row by row; the class of the integrated 0x0060FC30 and the matched 0x0072E6A0
class cScanningIterator_006EBD00
{
public:
	cScanningIterator_006EBD00() : x(0), z(0), step(1), area((int)0x80000000, (int)0x80000000, 0x7fffffff, 0x7fffffff)
	{
		Start(0, 0);
	}
	void SetArea(const cRZRect &newArea)
	{
		area = newArea;
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
	}
	void Start(int startX, int startZ)
	{
		x = startX;
		z = startZ;
		state = 0;
		if (!area.ContainsInclusive(x, z))
			state = 2;
	}
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > area.right)
			{
				x = area.left;
				z += step;
				if (z > area.bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		cellX = x;
		cellZ = z;
		return true;
	}
	char state;               // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	cRZRect area;             // +0x10
};
extern cIGZMessageServer2 *gMessageServer_00B43CCC;
void Bit1_Xor(uint32_t *bits, uint32_t *otherBits, int32_t width);                               // 0x00603E20
bool Bit1_RectTestAny(const uint32_t *bits, int32_t width, const cRZRect *cells);               // 0x00604350
bool Bit1_PixelTest(const uint32_t *bits, int32_t width, int32_t x, int32_t z);                 // 0x00603DD0

#pragma code_seg(".text$006EBD00")
// Sends the new power state of every changed cell to the power map, and a message for each block of 8 by 8 cells with a change.
void cSC4PowerSimulator::UpdatePoweredLots()
{
    cIGZMessageServer2 *server = gMessageServer_00B43CCC;
    unsigned size = city->CellCountX();
    Bit1_Xor(newPoweredBits, poweredBits, city->CellCountX());
    cScanningIterator_006EBD00 tiles;
    cRZRect tileArea;               // in blocks of 8 by 8 cells
    tileArea.left = 0;
    tileArea.right = (size >> 3) - 1;
    tileArea.top = 0;
    tileArea.bottom = (size >> 3) - 1;
    tiles.SetArea(tileArea);
    tiles.Start(0, 0);
    int tileX, tileZ;
    while (tiles.GetNext(tileX, tileZ))
    {
        cRZRect cells;
        cells.left = tileX * 8;
        cells.top = tileZ * 8;
        cells.right = cells.left + 7;
        cells.bottom = cells.top + 7;
        if (!Bit1_RectTestAny(newPoweredBits, size, &cells))
            continue;
        for (int x = cells.left; x <= cells.right; ++x)
        {
            for (int z = cells.top; z <= cells.bottom; ++z)
            {
                if (Bit1_PixelTest(newPoweredBits, size, x, z))
                {
                    bool hasWire = Bit1_PixelTest(wireBits, size, x, z);
                    bool powered = Bit1_PixelTest(poweredBits, size, x, z);
                    uint8_t cell;
                    if (hasWire)
                        cell = powered ? 2 : 1;
                    else
                        cell = 0;
                    poweredGrid->SetTractValue(x, z, cell);
                }
            }
        }
        if (cells.left <= cells.right || cells.top <= cells.bottom)
        {
            cRZMessage2Standard *message = new cRZMessage2Standard;
            message->AddRef();
            message->SetType(0x8a07ae00);
            message->SetData1(cells.left);
            message->SetData2(cells.top);
            message->SetData3(cells.right);
            message->SetData4(cells.bottom);
            server->MessagePost(message, false);
            message->Release();
        }
        hasPoweredGridChanged = true;
    }
}
#pragma code_seg()
