#ifndef SC4_TCELLPOINT_H
#define SC4_TCELLPOINT_H

// before drawing them, and so does the list node maker 0x48CAE0.
struct tCellPoint
{
	int x, z;
	tCellPoint() {}
	tCellPoint(const tCellPoint &other) : x(other.x), z(other.z) {}
};

#endif
