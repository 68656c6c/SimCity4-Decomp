#ifndef SC4_TCELLRECT_H
#define SC4_TCELLRECT_H

struct tCellRect
{
	int left, top, right, bottom;
	tCellRect() {}
	tCellRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};

#endif
