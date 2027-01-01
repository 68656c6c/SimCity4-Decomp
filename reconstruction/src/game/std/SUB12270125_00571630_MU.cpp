// cSC4Watercraft helper: list the cells along one edge of the visible cell rectangle (side taken modulo 4). Names inferred from the callees.
#include <vector>
#include "cS3DVector3.h"
#include "cSC4City.h"
#include "cSTETerrain.h"
struct cRect_00571630 { int left, top, right, bottom; };
struct cSC4TrafficNetworkMap_00571630 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual const cRect_00571630 &GetVisibleCellRect() const; };   // +0x44
extern cSC4TrafficNetworkMap_00571630 *g_b43d54_00571630;
extern cSTETerrain *g_b43cf4_00571630;
extern cSC4City *g_b43cec_00571630;
struct SC4Point_00571630
{
	int x, z;
	SC4Point_00571630() {}
	SC4Point_00571630(int x_, int z_) : x(x_), z(z_) {}
	SC4Point_00571630(const SC4Point_00571630 &o) : x(o.x), z(o.z) {}
};
#pragma code_seg(".text$00571630")
void __stdcall Fn571630_00571630(int &side, std::vector<SC4Point_00571630> &out)
{
	side %= 4;
	cRect_00571630 cells = g_b43d54_00571630->GetVisibleCellRect();
	cS3DVector3 position(0.0f, g_b43cf4_00571630->GetSeaLevel(), 0.0f);   // filled by the call below, not used afterwards
	float top = (float)cells.top;
	float left = (float)cells.left;
	cSC4City *city = g_b43cec_00571630;
	city->CellCenterToPosition((int)((cells.right - left) * 0.5f + left), (int)((cells.bottom - top) * 0.5f + top), position.x, position.z);
	int width = cells.right - cells.left;
	int height = cells.bottom - cells.top;
	int row = 0;
	switch (side)
	{
	case 0:
		{
			for (int column = 0; column < width; column++)
			{
				out.push_back(SC4Point_00571630(cells.left + column, cells.top));
			}
		}
		break;
	case 1:
		for (; row < height; row++)
		{
			out.push_back(SC4Point_00571630(cells.right, cells.top + row));
		}
		break;
	case 2:
		{
			for (int column = 0; column < width; column++)
			{
				out.push_back(SC4Point_00571630(cells.left + column, cells.bottom));
			}
		}
		break;
	case 3:
		for (; row < height; row++)
		{
			out.push_back(SC4Point_00571630(cells.left, cells.top + row));
		}
		break;
	}
}
#pragma code_seg()
