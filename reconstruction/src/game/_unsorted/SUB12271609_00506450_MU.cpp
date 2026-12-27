// flags: /O2 /G6 /GX /GR /MT
// Oriented box against oriented box, by separating axes; the result says whether the boxes overlap.
#include <math.h>
#pragma intrinsic(fabs)
struct Vec2_00506450
{
	float x, y;
	Vec2_00506450() {}
	Vec2_00506450(float x_, float y_) : x(x_), y(y_) {}
	Vec2_00506450(const Vec2_00506450 &o) : x(o.x), y(o.y) {}
	Vec2_00506450 &operator=(const Vec2_00506450 &o) { x = o.x; y = o.y; return *this; }
	Vec2_00506450 operator-(const Vec2_00506450 &o) const { return Vec2_00506450(x - o.x, y - o.y); }
	// a running sum, y before x: the original adds the products in this order (0x00506568, 0x005065AC)
	float Dot(const Vec2_00506450 &o) const { float sum = y * o.y; sum += x * o.x; return sum; }
};

struct Rotation2_00506450
{
	float c, s;
	Rotation2_00506450() {}
	Rotation2_00506450(float c_, float s_) : c(c_), s(s_) {}

	Rotation2_00506450 Inverse() const { Rotation2_00506450 r(c, -s); return r; }
	Rotation2_00506450 operator*(const Rotation2_00506450 &o) const;   // 0x00505240 (integrated)
	Vec2_00506450 AxisX() const { return Vec2_00506450(c, s); }
	Vec2_00506450 AxisY() const { return Vec2_00506450(-s, c); }
};
inline Vec2_00506450 operator*(const Rotation2_00506450 &r, const Vec2_00506450 &v) { return Vec2_00506450(r.c * v.x - r.s * v.y, r.s * v.x + r.c * v.y); }
struct OrientedBox2_00506450
{
	bool valid;
	Vec2_00506450 center;
	Vec2_00506450 extent;
	char pad_0x14[8];
	Rotation2_00506450 rotation;
	bool Intersects(const OrientedBox2_00506450 *other) const;
};
#pragma code_seg(".text$00506450")
bool OrientedBox2_00506450::Intersects(const OrientedBox2_00506450 *other) const
{
	if (!valid || !other->valid)
		return false;
	Vec2_00506450 offset = rotation.Inverse() * (other->center - center);
	Rotation2_00506450 turn = rotation.Inverse() * other->rotation;
	if (fabsf(offset.x) - (extent.x + fabsf(turn.c * other->extent.x) + fabsf(turn.AxisY().x * other->extent.y)) > 0.0f)
		return false;
	if (fabsf(offset.y) - (extent.y + fabsf(turn.s * other->extent.x) + fabsf(turn.c * other->extent.y)) > 0.0f)
		return false;
	if (fabsf(turn.AxisX().Dot(offset)) - (other->extent.x + fabsf(turn.c) * extent.x + fabsf(turn.s) * extent.y) > 0.0f)
		return false;
	if (fabsf(turn.AxisY().Dot(offset)) - (other->extent.y + fabsf(turn.AxisY().x) * extent.x + fabsf(turn.c) * extent.y) > 0.0f)
		return false;
	return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
