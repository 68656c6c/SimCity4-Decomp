#ifndef SC4_CRZRECT_H
#define SC4_CRZRECT_H
// cRZPoint and cRZRect: the framework's integer point and rectangle (8 and 16 bytes).
// Stand-alone on purpose: sources with their own interface declarations can include it.
// Members with an address are functions of the program; the others are inline.
// A member with an address and a body here has the body of the function at that address, and has to stay visible: cl expands
// it in some callers; in others (/O1) it stays a call, but cl knows that it writes no other memory and which registers it
// leaves alone. With a plain declaration 009A6FD7, 009D3F7B and 009D4720 do not match (earlier notes: nor 009AA991 and 009BE477).

struct cRZPoint
{
	cRZPoint() {}
	cRZPoint(int newX, int newY) : x(newX), y(newY) {}
	bool operator==(const cRZPoint &other) const;   // 0x00798070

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
	bool IsEmpty() const { return right <= left || bottom <= top; }   // 0x007C1870, our name: width or height is zero or negative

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
	void MoveTo(int x, int y) { int dx = x - left; int dy = y - top; Offset(dx, dy); }   // 0x00776F50, our name

	// 0x00664C60, our name: right and bottom edge excluded
	bool Contains(int x, int y) const { return x >= left && y >= top && x < right && y < bottom; }
	// 0x0043FDE0, our name: right and bottom edge included
	bool ContainsInclusive(int x, int y) const { return x >= left && y >= top && x <= right && y <= bottom; }

	// Becomes the smallest rectangle around a and b. False if its width or height is exactly 0 (IsEmpty also counts negative sizes).
	bool Unite(const cRZRect *a, const cRZRect *b);   // 0x005DC980, our name
	// A copy moved by offset.
	cRZRect OffsetBy(const cRZPoint &offset) const   // 0x00798090, our name
	{
		cRZRect result(*this);
		int dy = offset.y;
		int dx = offset.x;
		result.left += dx;
		result.top += dy;
		result.right += dx;
		result.bottom += dy;
		return result;
	}
	// The top left corner in place: left and top lie like the x and y of a point.
	const cRZPoint &TopLeft() const { return reinterpret_cast<const cRZPoint &>(left); }

	// Becomes the common part of a and b. Right and bottom edge included, so touching counts; false and all zero if there is none.
	bool Intersect(const cRZRect &a, const cRZRect &b);   // 0x0048ED90, our name
	bool Intersects(const cRZRect *other) const;   // 0x0099C1E1, our name: right and bottom edge excluded
	bool ContainsInclusive(const cRZPoint *point) const;   // 0x0094BD38, our name: right and bottom edge included
	void Union(const cRZRect &a, const cRZRect &b);   // 0x004665C0, our name: like Unite, without a result
	bool operator==(const cRZRect &other) const   // 0x005DC950: visible, since cl then keeps right and bottom of a rect passed to it in registers (0x009C54A2)
	{
		return left == other.left && top == other.top && right == other.right && bottom == other.bottom;
	}

	int left, top, right, bottom;
};

#endif
