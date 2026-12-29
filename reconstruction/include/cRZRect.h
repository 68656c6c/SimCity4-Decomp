#ifndef SC4_CRZRECT_H
#define SC4_CRZRECT_H
// cRZPoint and cRZRect: the framework's integer point and rectangle (8 and 16 bytes).
// Stand-alone on purpose: sources with their own interface declarations can include it.
// Members with an address are functions of the program; the others are inline.

struct cRZPoint
{
	int x, y;
};

struct cRZRect
{
	cRZRect() {}
	cRZRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}

	void Set(int l, int t, int r, int b)
	{
		left = l;
		top = t;
		right = r;
		bottom = b;
	}

	int Width() const { return right - left; }
	int Height() const { return bottom - top; }
	bool IsEmpty() const;                          // 0x007C1870, our name: width or height is zero or negative

	void Offset(int dx, int dy)
	{
		left += dx;
		right += dx;
		top += dy;
		bottom += dy;
	}
	void Inset(int dx, int dy)
	{
		left += dx;
		right -= dx;
		top += dy;
		bottom -= dy;
	}
	// Both move the top left corner to a position and keep the size.
	void MoveTo(const cRZPoint &position);         // 0x0082AE40, our name
	void MoveTo(int x, int y);                     // 0x00776F50, our name

	bool Contains(int x, int y) const;             // 0x00664C60, our name: right and bottom edge excluded
	bool ContainsInclusive(int x, int y) const;    // 0x0043FDE0, our name: right and bottom edge included

	// Becomes the smallest rectangle around a and b. False if its width or height is exactly 0 (IsEmpty also counts negative sizes).
	bool Unite(const cRZRect *a, const cRZRect *b);   // 0x005DC980, our name
	// A copy moved by offset.
	cRZRect OffsetBy(const cRZPoint &offset) const;   // 0x00798090, our name
	// The top left corner in place: left and top lie like the x and y of a point.
	const cRZPoint &TopLeft() const { return reinterpret_cast<const cRZPoint &>(left); }

	int left, top, right, bottom;
};

#endif
