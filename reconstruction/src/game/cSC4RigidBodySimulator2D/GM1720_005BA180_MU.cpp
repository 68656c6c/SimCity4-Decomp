// cSC4RigidBodySimulator2D: box against box collision test (separating axes, then the nearest contact).
// The bodies of both callees are visible here because the original compiler saw them: the caller's stack slots depend on it.
#include <math.h>
#pragma intrinsic(fabs)
struct Vec2_005BA2F0
{
	float x, y;
	Vec2_005BA2F0() {}
	Vec2_005BA2F0(float x_, float y_) : x(x_), y(y_) {}
	Vec2_005BA2F0(const Vec2_005BA2F0 &o) : x(o.x), y(o.y) {}
	Vec2_005BA2F0 &operator=(const Vec2_005BA2F0 &o) { x = o.x; y = o.y; return *this; }
	Vec2_005BA2F0 operator-(const Vec2_005BA2F0 &o) const { return Vec2_005BA2F0(x - o.x, y - o.y); }
	Vec2_005BA2F0 operator-() const { return Vec2_005BA2F0(-x, -y); }
	Vec2_005BA2F0 operator+(const Vec2_005BA2F0 &o) const { return Vec2_005BA2F0(x + o.x, y + o.y); }
	Vec2_005BA2F0 operator*(float f) const { return Vec2_005BA2F0(x * f, y * f); }
	Vec2_005BA2F0 Perp() const { return Vec2_005BA2F0(-y, x); }
};
inline float Dot_005BA2F0(Vec2_005BA2F0 a, Vec2_005BA2F0 b) { return a.x * b.x + a.y * b.y; }
inline float DotReference_005BA2F0(const Vec2_005BA2F0 &a, const Vec2_005BA2F0 &b) { return a.x * b.x + a.y * b.y; }
struct Rotation2_005BA2F0
{
	float c, s;
	Rotation2_005BA2F0() {}
	Rotation2_005BA2F0(float c_, float s_) { c = c_; s = s_; }
	Rotation2_005BA2F0 &operator=(const Rotation2_005BA2F0 &o) { c = o.c; s = o.s; return *this; }
	Rotation2_005BA2F0 Inverse() const { Rotation2_005BA2F0 r; r.c = c; r.s = -s; return r; }
	Rotation2_005BA2F0 &operator*=(const Rotation2_005BA2F0 &o)
	{
		float sine = s * o.c + c * o.s;
		c = c * o.c - s * o.s;
		s = sine;
		return *this;
	}
	Vec2_005BA2F0 AxisX() const { Vec2_005BA2F0 r; r.x = c; r.y = s; return r; }
	Vec2_005BA2F0 AxisY() const { Vec2_005BA2F0 r; r.x = -s; r.y = c; return r; }
};
inline Rotation2_005BA2F0 operator*(Rotation2_005BA2F0 a, const Rotation2_005BA2F0 &b) { return a *= b; }
struct Body2_005BA2F0
{
	Vec2_005BA2F0 position;          // +0x0
	Vec2_005BA2F0 velocity;          // +0x8
	char pad_0x10[0xc];
	float spin;             // +0x1c
	Vec2_005BA2F0 halfSize;          // +0x20
	char pad_0x28[0x6c - 0x28];
	Rotation2_005BA2F0 rotation;     // +0x6c
};
inline Vec2_005BA2F0 operator*(const Rotation2_005BA2F0 &r, const Vec2_005BA2F0 &v) { return Vec2_005BA2F0(r.c * v.x - r.s * v.y, r.s * v.x + r.c * v.y); }
// The corner of other that lies deepest in body along axis.
// (0x005BA080, defined in SUB12270351_005BA080_MU.cpp)
inline Vec2_005BA2F0 FindDeepestCorner_005BA2F0(const Body2_005BA2F0 *body, const Vec2_005BA2F0 &axis, const Body2_005BA2F0 *other)
{
	float distance = DotReference_005BA2F0(other->position - body->position, axis);
	float width = other->halfSize.x;
	Vec2_005BA2F0 across = other->rotation.AxisX() * width;
	float height = other->halfSize.y;
	Vec2_005BA2F0 along = other->rotation.AxisY() * height;
	if (DotReference_005BA2F0(across, axis) * distance > 0.0f)
		across = -across;
	if (DotReference_005BA2F0(along, axis) * distance > 0.0f)
		along = -along;
	Vec2_005BA2F0 corner = across + other->position + along;
	return corner;
}

// The velocity of b against a at a point both bodies touch.
#pragma code_seg(".text$005BA180")
Vec2_005BA2F0 RelativeVelocity_005BA2F0(const Body2_005BA2F0 *a, const Body2_005BA2F0 *b, const Vec2_005BA2F0 &point)
{
	Vec2_005BA2F0 armA = point - a->position;
	Vec2_005BA2F0 armB = point - b->position;
	Vec2_005BA2F0 velocityA = a->velocity + armA.Perp() * a->spin;
	Vec2_005BA2F0 velocityB = b->velocity + armB.Perp() * b->spin;
	Vec2_005BA2F0 velocity = velocityB - velocityA;
	return velocity;
}
#pragma code_seg()

#pragma code_seg(".text$005BA2F0")
bool __cdecl TestForCollision_005BA2F0(const Body2_005BA2F0 *a, const Body2_005BA2F0 *b, Vec2_005BA2F0 *normal, Vec2_005BA2F0 *point)
{
	Vec2_005BA2F0 offset;
	Rotation2_005BA2F0 turn;
	offset = a->rotation.Inverse() * (b->position - a->position);
	turn = a->rotation.Inverse() * b->rotation;
	if (fabsf(offset.x) - (fabsf(turn.AxisY().x * b->halfSize.y) + (float)fabsf(turn.c * b->halfSize.x) + a->halfSize.x) > 0.0f)
		return false;
	if (fabsf(offset.y) - (fabsf(turn.s * b->halfSize.x) + (float)fabsf(turn.AxisY().y * b->halfSize.y) + a->halfSize.y) > 0.0f)
		return false;
	if (fabsf(Dot_005BA2F0(turn.AxisX(), offset)) - (fabsf(turn.s) * a->halfSize.y + (float)fabsf(turn.c) * a->halfSize.x + b->halfSize.x) > 0.0f)
		return false;
	if (fabsf(Dot_005BA2F0(turn.AxisY(), offset)) - (fabsf(turn.AxisY().x) * a->halfSize.x + (float)fabsf(turn.AxisY().y) * a->halfSize.y + b->halfSize.y) > 0.0f)
		return false;
	Vec2_005BA2F0 corner0 = FindDeepestCorner_005BA2F0(a, a->rotation.AxisX(), b);
	Vec2_005BA2F0 corner1 = FindDeepestCorner_005BA2F0(a, a->rotation.AxisY(), b);
	Vec2_005BA2F0 corner2 = FindDeepestCorner_005BA2F0(b, b->rotation.AxisX(), a);
	Vec2_005BA2F0 corner3 = FindDeepestCorner_005BA2F0(b, b->rotation.AxisY(), a);
	float nearest = 1e37f;
	Vec2_005BA2F0 axis;
	if (fabsf(Dot_005BA2F0(corner0 - a->position, a->rotation.AxisY())) <= a->halfSize.y)
	{
		float depth = Dot_005BA2F0(corner0 - a->position, a->rotation.AxisX());
		axis = a->rotation.AxisX();
		if (DotReference_005BA2F0(axis, RelativeVelocity_005BA2F0(a, b, corner0)) * depth <= 0.0f)
		{
			*point = corner0;
			*normal = a->rotation.AxisX();
			nearest = (float)fabsf(depth);
		}
	}
	if (fabsf(Dot_005BA2F0(corner1 - a->position, a->rotation.AxisX())) <= a->halfSize.x)
	{
		float depth = Dot_005BA2F0(corner1 - a->position, a->rotation.AxisY());
		axis = a->rotation.AxisY();
		if (DotReference_005BA2F0(axis, RelativeVelocity_005BA2F0(a, b, corner1)) * depth <= 0.0f)
		{
			float distance = (float)fabsf(depth);
			if (distance < nearest)
			{
				nearest = distance;
				*point = corner1;
				*normal = a->rotation.AxisY();
			}
		}
	}
	if (fabsf(Dot_005BA2F0(corner2 - b->position, b->rotation.AxisY())) <= b->halfSize.y)
	{
		float depth = Dot_005BA2F0(corner2 - b->position, b->rotation.AxisX());
		axis = b->rotation.AxisX();
		if (DotReference_005BA2F0(axis, RelativeVelocity_005BA2F0(a, b, corner2)) * depth >= 0.0f)
		{
			float distance = (float)fabsf(depth);
			if (distance < nearest)
			{
				nearest = distance;
				*point = corner2;
				*normal = b->rotation.AxisX();
			}
		}
	}
	if (fabsf(Dot_005BA2F0(corner3 - b->position, b->rotation.AxisX())) <= b->halfSize.x)
	{
		float depth = Dot_005BA2F0(corner3 - b->position, b->rotation.AxisY());
		axis = b->rotation.AxisY();
		if (DotReference_005BA2F0(axis, RelativeVelocity_005BA2F0(a, b, corner3)) * depth >= 0.0f)
		{
			float distance = (float)fabsf(depth);
			if (distance < nearest)
			{
				nearest = distance;
				*point = corner3;
				*normal = b->rotation.AxisY();
			}
		}
	}
	return nearest < 1e35;
}
#pragma code_seg()
