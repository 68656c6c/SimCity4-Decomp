#ifndef SC4_CCELLRECT_H
#define SC4_CCELLRECT_H

struct cCellRect
{
	bool operator!=(const cCellRect &o) const { return left != o.left || top != o.top || right != o.right || bottom != o.bottom; }
	bool Intersect(const cCellRect &a, const cCellRect &b);  // 0x48ED90
	bool IsValid() const { return left <= right && top <= bottom; }
	void SetUnion(const cCellRect *a, const cCellRect *b);   // 0x004665C0
	int GetWidth() const { return right - left + 1; }
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
	bool operator==(const cCellRect &o) const { return left == o.left && top == o.top && right == o.right && bottom == o.bottom; }
	void Inflate(int cells) { left -= cells; top -= cells; right += cells; bottom += cells; }
	void Union(const cCellRect &other)
	{
		left = left < other.left ? left : other.left;
		top = top < other.top ? top : other.top;
		right = right > other.right ? right : other.right;
		bottom = bottom > other.bottom ? bottom : other.bottom;
	}
	void Offset(int x, int y) { left += x; top += y; right += x; bottom += y; }
	int left, top, right, bottom;
	cCellRect() {}
	cCellRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
	bool Contains(int x, int z) const { return x >= left && z >= top && x <= right && z <= bottom; }
	void Set(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
};

#endif
