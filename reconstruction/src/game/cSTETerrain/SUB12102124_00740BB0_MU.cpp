// cSTETerrain: calls a member function for the cells below a rotated square and returns the bounds of the cells it accepted.
#pragma pointers_to_members(full_generality, multiple_inheritance)
#include <math.h>
#pragma intrinsic(sin, cos)

struct tPoint2 { float x, z; tPoint2() {} };
struct tRotatedRect { tPoint2 corners[4]; };

// 0x00740AB0 sets up the corners. Its body precedes the caller in the binary's file: the caller keeps
// `this` in edx, a scratch register, over the call because this function does not use it.
#pragma code_seg(".text$00740AB0")
void ComputeRectAroundPoint(tPoint2 *corners, float centerX, float centerZ, float width, float depth, float angle)
{
	float cosine = (float)cos(angle);
	float sine = (float)sin(angle);
	corners[0].x = width * -0.5f;
	corners[0].z = depth * -0.5f;
	corners[1].x = corners[0].x;
	corners[1].z = -corners[0].z;
	corners[2].x = -corners[0].x;
	corners[2].z = corners[1].z;
	corners[3].x = corners[2].x;
	corners[3].z = corners[0].z;
	for (int i = 0; i < 4; i++)
	{
		float z = sine * corners[i].x + cosine * corners[i].z;
		corners[i].x = cosine * corners[i].x - sine * corners[i].z + centerX;
		corners[i].z = z + centerZ;
	}
}
#pragma code_seg()

struct tCellBounds
{
	int left, top, right, bottom;

	void Clear()
	{
		left = top = 0x7fffffff;
		right = bottom = 0x80000000;
	}
	void Include(int x, int z)
	{
		if (x < left)
			left = x;
		if (x > right)
			right = x;
		if (z < top)
			top = z;
		if (z > bottom)
			bottom = z;
	}
};

class cGrayScaleImage_00742180
{
public:
	char pad_0x00[8];
	unsigned int width, height;                         // +0x08
	char pad_0x10[0xc];
	unsigned char **pixels;                             // +0x1c, the first entry is the start of the image
};
struct tBrushFnInfo_00742180
{
	char pad_0x00[0x14];
	unsigned char intensity;                            // +0x14, image value for the current vertex
};

class cSTETerrain
{
public:
	typedef bool (cSTETerrain::*tCellFunction)(int cell, void *context);
	typedef bool (cSTETerrain::*tBrushFn)(int vertex, tBrushFnInfo_00742180 *info);

	void ApplyBrushAtLocation(const cGrayScaleImage_00742180 *image, int vertexX, int vertexZ, float size, float angle, tBrushFn brushFn, tBrushFnInfo_00742180 *info, tCellBounds *changedArea);
	void ApplyToCells(int x, int z, float size, float angle, tCellFunction function, unsigned int repeatCount, void *context, tCellBounds *bounds);

private:
	void ComputeSpans(tPoint2 *pts, int *lo, int *hi, int *minZ, int *maxZ);   // 0x00740BB0

	unsigned char pad_0x00[0x28];
	unsigned int cellsX, cellsZ;         // +0x28
	unsigned char pad_0x30[8];
	unsigned int mVertexCountX;                   // +0x38
};

extern float kInvCell_00740BB0;     // 0xB0D688, one cell / 16 m

// 0x00740BB0, as integrated in SUB12102124_00740BB0_MU.cpp. Visible to the caller in the binary: lastRow is compared in
// memory at the head of the row loop, so cl knows that its address does not escape (0.303 without this body).
#pragma code_seg(".text$00740BB0")
void cSTETerrain::ComputeSpans(tPoint2 *pts, int* lo, int* hi, int* minZ, int* maxZ)
{
    *minZ = 0x7fffffff;
    *maxZ = 0x80000000;
    for (int k = 0; k < 4; k++) {
        int z = (int)(kInvCell_00740BB0 * pts[k].z);
        if (z > *maxZ) *maxZ = z;
        if (z < *minZ) *minZ = z;
    }
    if (*minZ < 0) *minZ = 0;
    if ((unsigned)*maxZ > cellsZ) *maxZ = cellsZ;
    for (int z = *minZ; z <= *maxZ; z++) {
        lo[z] = 0x7fffffff;
        hi[z] = 0x80000000;
        float fz = (float)z * 16.0f;
        for (int i = 0; i < 4; i++) {
            int j = (i + 1) % 4;
            if ((pts[i].z <= fz && pts[j].z > fz) || (pts[j].z <= fz && fz < pts[i].z)) {
                int x;
                if (pts[i].x == pts[j].x)
                    x = (int)(kInvCell_00740BB0 * pts[i].x);
                else
                    x = (int)((float)(int)(pts[i].x + (pts[j].x - pts[i].x) / (pts[j].z - pts[i].z) * (fz - pts[i].z)) * kInvCell_00740BB0);
                if (x < lo[z]) lo[z] = x;
                if (x > hi[z]) hi[z] = x;
            }
        }
        if (lo[z] < 0) lo[z] = 0;
        hi[z]++;
        if ((unsigned)hi[z] > cellsX) hi[z] = cellsX;
    }
}
#pragma code_seg()

#pragma code_seg(".text$00742180")
// calls brushFn for every vertex under the rotated image, with the image value at that vertex
void cSTETerrain::ApplyBrushAtLocation(const cGrayScaleImage_00742180 *image, int vertexX, int vertexZ, float size, float angle, tBrushFn brushFn, tBrushFnInfo_00742180 *info, tCellBounds *changedArea)
{
	unsigned int width = image->width;
	unsigned int height = image->height;
	float halfWidth = width * 0.5f;
	float halfHeight = height * 0.5f;
	const unsigned char *pixels = *image->pixels;
	float metersPerPixel = size / width;
	float pixelsPerCell = 16.0f / metersPerPixel;
	float cosine = static_cast<float>(cos(angle));
	float sine = static_cast<float>(sin(angle));
	float centerX = vertexX * 16.0f;
	float centerZ = vertexZ * 16.0f;
	float extentZ = height * metersPerPixel;
	tPoint2 corners[4];
	ComputeRectAroundPoint(corners, centerX, centerZ, size, extentZ, angle);
	int firstX[257];
	int lastX[257];
	int firstZ, lastZ;
	ComputeSpans(corners, firstX, lastX, &firstZ, &lastZ);
	float stepU = cosine * pixelsPerCell;
	float stepV = -sine * pixelsPerCell;
	changedArea->right = changedArea->bottom = 0x80000000;
	changedArea->left = changedArea->top = 0x7fffffff;
	for (int z = firstZ; z <= lastZ; ++z)
	{
		float u = (firstX[z] - vertexX) * pixelsPerCell;
		float v = (z - vertexZ) * pixelsPerCell;
		float rotatedV = v * cosine - u * sine;
		u = u * cosine + v * sine;
		v = rotatedV;
		u += halfWidth;
		v += halfHeight;
		int vertex = mVertexCountX * z + firstX[z];
		for (int x = firstX[z]; x <= lastX[z]; ++x, ++vertex)
		{
			unsigned int pixelX = static_cast<int>(u);
			unsigned int pixelY = static_cast<int>(v);
			if (pixelX < width && pixelY < height)
			{
				info->intensity = pixels[pixelY * width + pixelX];
				if ((this->*brushFn)(vertex, info))
				{
					if (x < changedArea->left)
						changedArea->left = x;
					if (x > changedArea->right)
						changedArea->right = x;
					if (z < changedArea->top)
						changedArea->top = z;
					if (z > changedArea->bottom)
						changedArea->bottom = z;
				}
			}
			u += stepU;
			v += stepV;
		}
	}
}
#pragma code_seg()

#pragma code_seg(".text$00742440")
void cSTETerrain::ApplyToCells(int x, int z, float size, float angle, tCellFunction function, unsigned int repeatCount, void *context, tCellBounds *bounds)
{
	int lastRow;
	int firstRow;
	tRotatedRect rect;
	int lastCells[257];
	int firstCells[257];
	ComputeRectAroundPoint(rect.corners, x * 16.0f, z * 16.0f, size, size, angle);
	ComputeSpans(rect.corners, firstCells, lastCells, &firstRow, &lastRow);
	bounds->bottom = 0x80000000;
	bounds->right = 0x80000000;
	bounds->top = 0x7fffffff;
	bounds->left = 0x7fffffff;
	for (unsigned int i = 0; i < repeatCount; ++i)
	{
		for (int row = firstRow; row <= lastRow; ++row)
		{
			int cell = row * mVertexCountX + firstCells[row];
			for (int column = firstCells[row]; column <= lastCells[row]; ++column, ++cell)
			{
				if ((this->*function)(cell, context))
				{
					if (column < bounds->left)
						bounds->left = column;
					if (column > bounds->right)
						bounds->right = column;
					if (row < bounds->top)
						bounds->top = row;
					if (row > bounds->bottom)
						bounds->bottom = row;
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSTETerrain/SUB12102124_00740BB0_MU.cpp
// merge-vas: 00742440
