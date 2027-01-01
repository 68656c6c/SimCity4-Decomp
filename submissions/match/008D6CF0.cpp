// RZDrawDrawCircle (0x008D6CF0): draws a circle or ring into a 16-bit buffer, clipped to the buffer.
// The circle fills the square from (left, top) with the side right - left; the bottom argument is ignored.
// A thickness of at least half the side (rounded down) fills the circle with FillEllipse, before any other check.
// Otherwise 1 draws an outline of single pixels, and a larger thickness is drawn as horizontal and vertical spans,
// in eight octants at once: first along the outer circle, then along the inner one. Thickness 0, right < left or a
// coordinate beyond +-0x1000 returns false without drawing. The caller locks the buffer.
#include "cIGZBuffer.h"

void FillEllipse(cIGZBuffer *buffer, int32_t left, int32_t top, int32_t right, int32_t bottom, uint32_t color);   // 0x00932670

// Where the outer circle crosses a row: x, and x rows as a pixel offset for the mirrored octants.
struct RowEdge
{
	int32_t x;
	int32_t xPitch;
};

// codegen-only: a helper, because both values are read before the first write (008D7915-008D7924)
__forceinline void SetEdge(RowEdge *table, int32_t y, int32_t x, int32_t xPitch)
{
	table[y].x = x;
	table[y].xPitch = xPitch;
}

// Midpoint walk over one octant, from the top: x grows with every step, y shrinks when Step returns true.
struct OctantWalker
{
	int32_t radius;
	int32_t error;
	int32_t errorEast;        // added to error when only x moves
	int32_t errorSouthEast;   // added to error when y moves too
	int32_t y;
	int32_t x;
	int32_t xPitch;           // x rows, in pixels
	int32_t yPitch;           // y rows, in pixels; the caller of Step moves it

	__forceinline bool Step(int32_t pitch)
	{
		x++;
		xPitch += pitch;
		if (error < 0)
		{
			error += errorEast;
			errorEast += 2;
			errorSouthEast += 2;
			return false;
		}
		error += errorSouthEast;
		errorEast += 2;
		errorSouthEast += 4;
		y--;
		return true;
	}
};

__forceinline bool InRange(int32_t v, int32_t size) { return v >= 0 && v < size; }

#define PLOT(px, py, ptr) if (InRange(px, width) && InRange(py, height)) *(ptr) = color

// Fill to the right, left, down and up, both ends included.
#define RUN_R(s, e) { for (uint16_t *p = (s); p <= (e); p++) *p = color; }
#define RUN_L(s, e) { for (uint16_t *p = (s); p >= (e); p--) *p = color; }
#define RUN_D(s, e) { for (uint16_t *p = (s); p <= (e); p += pitch) *p = color; }
#define RUN_U(s, e) { for (uint16_t *p = (s); p >= (e); p -= pitch) *p = color; }

// Horizontal span on row y from x = ax (at s) to x = bx (at e); sc and ec replace an end outside the buffer.
// sic: the right edge is passed as column width, one pixel behind the row, and that pixel is written too;
// a span with both ends outside is not drawn, even when it crosses the buffer.
// codegen-only: the last test is written out, the others call InRange; known only from the bytes.
#define HSPAN(ax, bx, y, s, e, sc, ec, RUN) \
	if (InRange(ax, width) && InRange(y, height)) { if (InRange(bx, width)) RUN(s, e) else RUN(s, ec) } \
	else if ((bx) >= 0 && (bx) < width && (y) >= 0 && (y) < height) RUN(sc, e)
// Vertical span on column x from y = ay to y = by; not drawn either when both ends are outside.
#define VSPAN(x, ay, by, s, e, sc, ec, RUN) \
	if (InRange(x, width) && InRange(ay, height)) { if (InRange(by, height)) RUN(s, e) else RUN(s, ec) } \
	else if (InRange(x, width) && InRange(by, height)) RUN(sc, e)

#pragma code_seg(".text$008D6CF0")
bool RZDrawDrawCircle(cIGZBuffer *buffer, int32_t left, int32_t top, int32_t right, int32_t bottom, uint32_t color, uint32_t thickness)
{
	RowEdge table[8192];
	bottom = top + right - left;
	int32_t cx = (left + right) / 2;
	int32_t cy = top + (right - left) / 2;
	int32_t radius = (right - left) / 2;
	int32_t width = buffer->Width();
	int32_t height = buffer->Height();
	if (thickness >= (uint32_t)(right - left) >> 1)
	{
		FillEllipse(buffer, left, top, right, bottom, color);
		return true;
	}
	if (thickness < 1 || left > 0x1000 || left < -0x1000 || top > 0x1000 || top < -0x1000 ||
	    right > 0x1000 || right < -0x1000 || bottom > 0x1000 || bottom < -0x1000 || right < left)
		return false;

	int32_t pitch = buffer->GetColorSurfaceStride() >> 1;
	uint16_t *bits = (uint16_t *)buffer->GetColorSurfaceBits();
	OctantWalker outer;
	OctantWalker inner;
	uint16_t *lastRow = bits + (height - 1) * pitch;
	uint16_t *center = bits + cy * pitch + cx;
	outer.radius = radius;
	inner.radius = radius - thickness;
	outer.error = 1 - outer.radius;
	inner.error = 1 - inner.radius;
	outer.errorEast = 3;
	inner.errorEast = 3;
	outer.errorSouthEast = 5 - 2 * outer.radius;
	outer.y = outer.radius;
	inner.y = inner.radius;
	inner.errorSouthEast = 5 - 2 * inner.radius;
	outer.x = 0;
	inner.x = 0;
	outer.xPitch = 0;
	inner.xPitch = 0;
	outer.yPitch = ((right - left) / 2) * pitch;   // codegen-only: the radius written out; known only from the bytes
	inner.yPitch = inner.radius * pitch;

	// The four points on the axes.
	if (InRange(cx + radius, width) && InRange(cy, height))
		center[radius] = color;
	if (InRange(cx - radius, width) && InRange(cy, height))
		center[-radius] = color;
	// codegen-only: this test is written out; known only from the bytes
	if (cx >= 0 && cx < width && cy - radius >= 0 && cy - radius < height)
		center[-outer.yPitch] = color;
	if (InRange(cx, width) && InRange(cy + radius, height))
		center[outer.yPitch] = color;

	if (thickness == 1)
	{
		while (outer.y > outer.x)
		{
			if (outer.Step(pitch))
				outer.yPitch -= pitch;
			PLOT(cx - outer.x, cy - outer.y, center - (outer.yPitch + outer.x));
			PLOT(cx + outer.x, cy - outer.y, center + (outer.x - outer.yPitch));
			PLOT(cx + outer.y, cy - outer.x, center + (outer.y - outer.xPitch));
			PLOT(cx + outer.y, cy + outer.x, center + (outer.xPitch + outer.y));
			PLOT(cx + outer.x, cy + outer.y, center + (outer.yPitch + outer.x));
			PLOT(cx - outer.x, cy + outer.y, center + (outer.yPitch - outer.x));
			PLOT(cx - outer.y, cy + outer.x, center + (outer.xPitch - outer.y));
			PLOT(cx - outer.y, cy - outer.x, center - (outer.xPitch + outer.y));
		}
		return true;
	}
	// Rows where the ring is solid: whole spans between the two octants of the outer circle.
	while (outer.y > inner.radius && outer.y > outer.x + 1)
	{
		if (outer.Step(pitch))
		{
			outer.yPitch -= pitch;
			HSPAN(cx - outer.x, cx + outer.x, cy - outer.y, center - (outer.yPitch + outer.x), center + (outer.x - outer.yPitch),
			      center - (outer.yPitch + cx), center + (width - outer.yPitch - cx), RUN_R);
			VSPAN(cx + outer.y, cy - outer.x, cy + outer.x, center + (outer.y - outer.xPitch), center + (outer.xPitch + outer.y),
			      bits + (cx + outer.y), lastRow + (cx + outer.y), RUN_D);
			HSPAN(cx + outer.x, cx - outer.x, cy + outer.y, center + (outer.yPitch + outer.x), center + (outer.yPitch - outer.x),
			      center + (outer.yPitch - cx + width), center + (outer.yPitch - cx), RUN_L);
			VSPAN(cx - outer.y, cy + outer.x, cy - outer.x, center + (outer.xPitch - outer.y), center - (outer.xPitch + outer.y),
			      lastRow + (cx - outer.y), bits + (cx - outer.y), RUN_U);
		}
	}
	if (outer.y > inner.radius)
	{
		// The ring is solid up to the diagonal: shrinking squares fill it down to the square around the inner circle;
		// the last loop fills the corners of that square.
		// codegen-only: one step up in front of the loop, which takes it back; known only from the bytes
		outer.xPitch += pitch;
		outer.x++;
		while (outer.x > inner.radius)
		{
			outer.xPitch -= pitch;
			outer.x--;
			HSPAN(cx - outer.x, cx + outer.x, cy - outer.x, center - (outer.xPitch + outer.x), center + (outer.x - outer.xPitch),
			      center - (outer.xPitch + cx), center + (width - outer.xPitch - cx), RUN_R);
			VSPAN(cx + outer.x, cy - outer.x, cy + outer.x, center + (outer.x - outer.xPitch), center + (outer.xPitch + outer.x),
			      bits + (cx + outer.x), lastRow + (cx + outer.x), RUN_D);
			HSPAN(cx + outer.x, cx - outer.x, cy + outer.x, center + (outer.xPitch + outer.x), center + (outer.xPitch - outer.x),
			      center + (outer.xPitch - cx + width), center + (outer.xPitch - cx), RUN_L);
			VSPAN(cx - outer.x, cy + outer.x, cy - outer.x, center + (outer.xPitch - outer.x), center - (outer.xPitch + outer.x),
			      lastRow + (cx - outer.x), bits + (cx - outer.x), RUN_U);
		}
	}
	else
	{
		// Finish the outer octant first; the rows are drawn when the inner circle gets there.
		while (outer.y > outer.x + 1)
		{
			if (outer.Step(pitch))
				SetEdge(table, outer.y, outer.x, outer.xPitch);
		}
		while (inner.y > outer.x + 1)
		{
			if (inner.Step(pitch))
			{
				inner.yPitch -= pitch;
				HSPAN(cx - table[inner.y].x, cx - inner.x, cy - inner.y, center - (inner.yPitch + table[inner.y].x), center - (inner.yPitch + inner.x),
				      center - (inner.yPitch + cx), center + (width - inner.yPitch - cx), RUN_R);
				HSPAN(cx + inner.x, cx + table[inner.y].x, cy - inner.y, center + (inner.x - inner.yPitch), center + (table[inner.y].x - inner.yPitch),
				      center - (inner.yPitch + cx), center + (width - inner.yPitch - cx), RUN_R);
				VSPAN(cx + inner.y, cy - table[inner.y].x, cy - inner.x, center + (inner.y - table[inner.y].xPitch), center + (inner.y - inner.xPitch),
				      bits + (cx + inner.y), lastRow + (cx + inner.y), RUN_D);
				VSPAN(cx + inner.y, cy + inner.x, cy + table[inner.y].x, center + (inner.xPitch + inner.y), center + (table[inner.y].xPitch + inner.y),
				      bits + (cx + inner.y), lastRow + (cx + inner.y), RUN_D);
				// sic: the original clips the start of this leftward span to the left edge, so a span that starts right of the buffer is lost (but for a pixel in column 0).
				HSPAN(cx + table[inner.y].x, cx + inner.x, cy + inner.y, center + (inner.yPitch + table[inner.y].x), center + (inner.yPitch + inner.x),
				      center + (inner.yPitch - cx), center + (inner.yPitch - cx), RUN_L);
				HSPAN(cx - inner.x, cx - table[inner.y].x, cy + inner.y, center + (inner.yPitch - inner.x), center + (inner.yPitch - table[inner.y].x),
				      center + (inner.yPitch - cx + width), center + (inner.yPitch - cx), RUN_L);
				VSPAN(cx - inner.y, cy + table[inner.y].x, cy + inner.x, center + (table[inner.y].xPitch - inner.y), center + (inner.xPitch - inner.y),
				      lastRow + (cx - inner.y), bits + (cx - inner.y), RUN_U);
				VSPAN(cx - inner.y, cy - inner.x, cy - table[inner.y].x, center - (inner.xPitch + inner.y), center - (table[inner.y].xPitch + inner.y),
				      lastRow + (cx - inner.y), bits + (cx - inner.y), RUN_U);
			}
		}
	}
	// sic: the last step can pass the diagonal (x > y), which reverses the spans. They draw nothing then, unless a
	// buffer edge lies between their ends: a span that is clipped there runs on to the opposite edge (not the two
	// lower horizontal spans, whose edges are swapped, see below).
	while (inner.y >= inner.x)
	{
		if (inner.Step(pitch))
		{
			inner.yPitch -= pitch;
			HSPAN(cx - inner.y, cx - inner.x, cy - inner.y, center - (inner.yPitch + inner.y), center - (inner.yPitch + inner.x),
			      center - (inner.yPitch + cx), center + (width - inner.yPitch - cx), RUN_R);
			HSPAN(cx + inner.x, cx + inner.y, cy - inner.y, center + (inner.x - inner.yPitch), center + (inner.y - inner.yPitch),
			      center - (inner.yPitch + cx), center + (width - inner.yPitch - cx), RUN_R);
			VSPAN(cx + inner.y, cy - inner.y, cy - inner.x, center + (inner.y - inner.yPitch), center + (inner.y - inner.xPitch),
			      bits + (cx + inner.y), lastRow + (cx + inner.y), RUN_D);
			VSPAN(cx + inner.y, cy + inner.x, cy + inner.y, center + (inner.xPitch + inner.y), center + (inner.yPitch + inner.y),
			      bits + (cx + inner.y), lastRow + (cx + inner.y), RUN_D);
			// sic: in the next two spans the original swaps the left and right edge, so a span that crosses either edge is lost (but for a pixel in column 0).
			HSPAN(cx + inner.y, cx + inner.x, cy + inner.y, center + (inner.yPitch + inner.y), center + (inner.yPitch + inner.x),
			      center + (inner.yPitch - cx), center + (inner.yPitch - cx + width), RUN_L);
			HSPAN(cx - inner.x, cx - inner.y, cy + inner.y, center + (inner.yPitch - inner.x), center + (inner.yPitch - inner.y),
			      center + (inner.yPitch - cx), center + (inner.yPitch - cx + width), RUN_L);
			VSPAN(cx - inner.y, cy + inner.y, cy + inner.x, center + (inner.yPitch - inner.y), center + (inner.xPitch - inner.y),
			      lastRow + (cx - inner.y), bits + (cx - inner.y), RUN_U);
			VSPAN(cx - inner.y, cy - inner.x, cy - inner.y, center - (inner.xPitch + inner.y), center - (inner.yPitch + inner.y),
			      lastRow + (cx - inner.y), bits + (cx - inner.y), RUN_U);
		}
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
