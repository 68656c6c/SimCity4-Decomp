#ifndef SC4_SC4RECT_H
#define SC4_SC4RECT_H
// Rectangle of the game. The shared interfaces declare it; this is its definition. SC4Rect and UnionRect are names of the Mac build
// (names/mac64_pairs.tsv: 0x004665C0, paired by its callers). The names of the members and of the other methods are ours.
// Rectangles of cells include their last column and row, so Width() and Height() add one.
template <class T> struct SC4Rect
{
	SC4Rect() {}
	SC4Rect(const T &newLeft, const T &newTop, const T &newRight, const T &newBottom) : left(newLeft), top(newTop), right(newRight), bottom(newBottom) {}
	template <class U> SC4Rect(const SC4Rect<U> &other) : left((T)other.left), top((T)other.top), right((T)other.right), bottom((T)other.bottom) {}

	T Width() const { return right - left + 1; }
	T Height() const { return bottom - top + 1; }
	// Inline in the original too: written out in the condition of 0x0074D010, cl no longer expands visited.lower_bound() behind it.
	bool Contains(T x, T z) const { return x >= left && z >= top && x <= right && z <= bottom; }   // 0x0043FDE0 for int
	bool Intersects(const SC4Rect &other) const { return right >= other.left && left <= other.right && bottom >= other.top && top <= other.bottom; }
	void Set(T newLeft, T newTop, T newRight, T newBottom)
	{
		left = newLeft;
		top = newTop;
		right = newRight;
		bottom = newBottom;
	}
	void Inflate(T amount)
	{
		left -= amount;
		top -= amount;
		right += amount;
		bottom += amount;
	}
	// Offset is inferred: 0x0072B480 moves a rectangle by the corner of a lot, twice, and no name for it is known.
	void Offset(T x, T z)
	{
		left += x;
		top += z;
		right += x;
		bottom += z;
	}
	// The rectangle between two opposite corners. The original loads all four coordinates before the first store.
	void SetCorners(T x1, T z1, T x2, T z2)
	{
		left = x1 < x2 ? x1 : x2;
		top = z1 < z2 ? z1 : z2;
		right = x1 > x2 ? x1 : x2;
		bottom = z1 > z2 ? z1 : z2;
	}
	void UnionRect(const SC4Rect &a, const SC4Rect &b);   // 0x004665C0 for int
	// Becomes the common part of a and b, touching counts. False and all zero if there is none.
	bool Intersect(const SC4Rect &a, const SC4Rect &b);   // 0x0048ED90 for int, on the Mac probably IntersectRect

	T left, top, right, bottom;
};

#endif
