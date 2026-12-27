// flags:
// cSC4CameraControl_007CC650::ClampScrollToBounds (0x7CC650): keeps a scroll from "from" to "to" inside the convex scroll bounds,
// sliding along the first edge that is hit. Member names inferred.
#include <vector>
extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
extern float DAT_00b0dc3c_007CC650;                                     // 1.0f
struct cS3DVector2_007CC650
{
	float x, y;
	cS3DVector2_007CC650() {}
	cS3DVector2_007CC650(float x, float y) : x(x), y(y) {}
	cS3DVector2_007CC650(const cS3DVector2_007CC650 &other) : x(other.x), y(other.y) {}
	cS3DVector2_007CC650 &operator=(const cS3DVector2_007CC650 &other) { x = other.x; y = other.y; return *this; }
	float Length() const { return (float)sqrt(x * x + y * y); }
	cS3DVector2_007CC650 &operator*=(float scale) { x *= scale; y *= scale; return *this; }
	void Normalize() { *this *= DAT_00b0dc3c_007CC650 / Length(); }
};
inline cS3DVector2_007CC650 operator+(const cS3DVector2_007CC650 &a, const cS3DVector2_007CC650 &b) { return cS3DVector2_007CC650(a.x + b.x, a.y + b.y); }
inline cS3DVector2_007CC650 operator-(const cS3DVector2_007CC650 &a, const cS3DVector2_007CC650 &b) { return cS3DVector2_007CC650(a.x - b.x, a.y - b.y); }
inline cS3DVector2_007CC650 operator*(const cS3DVector2_007CC650 &a, float scale) { return cS3DVector2_007CC650(a.x * scale, a.y * scale); }
inline float Dot_007CC650(const cS3DVector2_007CC650 &a, const cS3DVector2_007CC650 &b) { return a.x * b.x + a.y * b.y; }

class cSC4CameraControl_007CC650
{
public:
	void ClampScrollToBounds(const cS3DVector2_007CC650 *from, const cS3DVector2_007CC650 *to, cS3DVector2_007CC650 *result);
private:
	char pad_0x000[0x148];
	bool scrollBoundsEnabled;                                  // +0x148
	std::vector<cS3DVector2_007CC650> scrollBounds;                     // +0x14c
};
#pragma code_seg(".text$007CC650")
void cSC4CameraControl_007CC650::ClampScrollToBounds(const cS3DVector2_007CC650 *from, const cS3DVector2_007CC650 *to, cS3DVector2_007CC650 *result)
{
	if (!scrollBoundsEnabled)
	{
		*result = *to;
		return;
	}
	if (scrollBounds.empty())
	{
		*result = *to;
		return;
	}
	cS3DVector2_007CC650 start = *from;
	cS3DVector2_007CC650 end = *to;
	bool hitForward = false;
	bool hitBackward = false;
	unsigned int pass = 0;
	if (pass < scrollBounds.size())
	{
		do
		{
			float nearest = 1.0f;
			const cS3DVector2_007CC650 *edgeStart = 0;
			const cS3DVector2_007CC650 *edgeEnd = 0;
			const cS3DVector2_007CC650 *corner = &scrollBounds.back();
			for (unsigned int i = 0; i < scrollBounds.size(); ++i)
			{
				const cS3DVector2_007CC650 *previous = corner;
				corner = &scrollBounds[i];
				cS3DVector2_007CC650 edge = *previous - *corner;
				float length = edge.Length();
				if (length < 1e-08)
					continue;
				cS3DVector2_007CC650 normal(edge.y / length, -edge.x / length);
				float distance = Dot_007CC650(normal, *previous);
				float endDistance = Dot_007CC650(normal, end) - distance;
				if (endDistance > 0.0f)
					continue;
				float startDistance = Dot_007CC650(normal, start) - distance;
				if (startDistance <= endDistance)
					continue;
				float t = startDistance / (startDistance - endDistance);
				if (t < nearest)
				{
					nearest = t;
					edgeStart = previous;
					edgeEnd = corner;
				}
			}
			if (!edgeStart)
			{
				*result = end;
				break;
			}
			float t = nearest < 0.001f ? 0.0f : nearest - 0.0001f;
			cS3DVector2_007CC650 rest = (end - start) * (float)(1.0 - t);
			cS3DVector2_007CC650 hit = end - rest;
			start = hit;
			cS3DVector2_007CC650 direction = *edgeEnd - *edgeStart;
			bool hitBefore;
			if (Dot_007CC650(*to - *from, direction) < 0.0f)
			{
				hitBackward = true;
				hitBefore = hitForward;
			}
			else
			{
				hitForward = true;
				hitBefore = hitBackward;
			}
			if (hitBefore)
			{
				*result = hit;
				break;
			}
			direction.Normalize();
			end = hit + direction * Dot_007CC650(direction, rest);
			++pass;
		} while (pass < scrollBounds.size());
	}
	if (pass == scrollBounds.size())
		*result = *from;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
