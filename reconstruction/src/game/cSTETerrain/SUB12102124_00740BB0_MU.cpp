// cSTETerrain: calls a member function for the cells below a rotated square and returns the bounds of the cells it accepted.
#include <math.h>
#include "cSTETerrain.h"
#include "SC4Point.h"
#pragma intrinsic(sin, cos)

struct tRotatedRect { SC4Point<float> corners[4]; };

// 0x00740AB0 sets up the corners. Its body precedes the caller in the binary's file: the caller keeps
// `this` in edx, a scratch register, over the call because this function does not use it.
#pragma code_seg(".text$00740AB0")
void ComputeRectAroundPoint(SC4Point<float> *corners, float centerX, float centerZ, float width, float depth, float angle)
{
	float cosine = (float)cos(angle);
	float sine = (float)sin(angle);
	corners[0].x = width * -0.5f;
	corners[0].y = depth * -0.5f;
	corners[1].x = corners[0].x;
	corners[1].y = -corners[0].y;
	corners[2].x = -corners[0].x;
	corners[2].y = corners[1].y;
	corners[3].x = corners[2].x;
	corners[3].y = corners[0].y;
	for (int i = 0; i < 4; i++)
	{
		float z = sine * corners[i].x + cosine * corners[i].y;
		corners[i].x = cosine * corners[i].x - sine * corners[i].y + centerX;
		corners[i].y = z + centerZ;
	}
}
#pragma code_seg()

class cGrayScaleImage_00742180
{
public:
	char pad_0x00[8];
	unsigned int width, height;                         // +0x08
	char pad_0x10[0xc];
	unsigned char **pixels;                             // +0x1c, the first entry is the start of the image
};

extern float kInvCell_00740BB0;     // 0xB0D688, one cell / 16 m

// 0x00740BB0, as integrated in SUB12102124_00740BB0_MU.cpp. Visible to the caller in the binary: lastRow is compared in
// memory at the head of the row loop, so cl knows that its address does not escape (0.303 without this body).
#pragma code_seg(".text$00740BB0")
void cSTETerrain::ComputeSpansForRectangle(SC4Point<float> *pts, int32_t *lo, int32_t *hi, int32_t &minZ, int32_t &maxZ) const
{
    minZ = 0x7fffffff;
    maxZ = 0x80000000;
    for (int k = 0; k < 4; k++) {
        int z = (int)(kInvCell_00740BB0 * pts[k].y);
        if (z > maxZ) maxZ = z;
        if (z < minZ) minZ = z;
    }
    if (minZ < 0) minZ = 0;
    if ((unsigned)maxZ > cellCountZ) maxZ = cellCountZ;
    for (int z = minZ; z <= maxZ; z++) {
        lo[z] = 0x7fffffff;
        hi[z] = 0x80000000;
        float fz = (float)z * 16.0f;
        for (int i = 0; i < 4; i++) {
            int j = (i + 1) % 4;
            if ((pts[i].y <= fz && pts[j].y > fz) || (pts[j].y <= fz && fz < pts[i].y)) {
                int x;
                if (pts[i].x == pts[j].x)
                    x = (int)(kInvCell_00740BB0 * pts[i].x);
                else
                    x = (int)((float)(int)(pts[i].x + (pts[j].x - pts[i].x) / (pts[j].y - pts[i].y) * (fz - pts[i].y)) * kInvCell_00740BB0);
                if (x < lo[z]) lo[z] = x;
                if (x > hi[z]) hi[z] = x;
            }
        }
        if (lo[z] < 0) lo[z] = 0;
        hi[z]++;
        if ((unsigned)hi[z] > cellCountX) hi[z] = cellCountX;
    }
}
#pragma code_seg()

#pragma code_seg(".text$00742180")
// calls brushFn for every vertex under the rotated image, with the image value at that vertex
void cSTETerrain::ApplyBrushAtLocation(const cS3DTextureBufferInfo *bufferInfo, int32_t vertexX, int32_t vertexZ, float size, float angle, tBrushFunction brushFn, tBrushContext &info, SC4Rect<int32_t> &changedArea)
{
	const cGrayScaleImage_00742180 *image = reinterpret_cast<const cGrayScaleImage_00742180 *>(bufferInfo);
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
	SC4Point<float> corners[4];
	ComputeRectAroundPoint(corners, centerX, centerZ, size, extentZ, angle);
	int firstX[257];
	int lastX[257];
	int firstZ, lastZ;
	ComputeSpansForRectangle(corners, firstX, lastX, firstZ, lastZ);
	float stepU = cosine * pixelsPerCell;
	float stepV = -sine * pixelsPerCell;
	changedArea.right = changedArea.bottom = 0x80000000;
	changedArea.left = changedArea.top = 0x7fffffff;
	for (int z = firstZ; z <= lastZ; ++z)
	{
		float u = (firstX[z] - vertexX) * pixelsPerCell;
		float v = (z - vertexZ) * pixelsPerCell;
		float rotatedV = v * cosine - u * sine;
		u = u * cosine + v * sine;
		v = rotatedV;
		u += halfWidth;
		v += halfHeight;
		int vertex = vertexCountX * z + firstX[z];
		for (int x = firstX[z]; x <= lastX[z]; ++x, ++vertex)
		{
			unsigned int pixelX = static_cast<int>(u);
			unsigned int pixelY = static_cast<int>(v);
			if (pixelX < width && pixelY < height)
			{
				info.value = pixels[pixelY * width + pixelX];
				if ((this->*brushFn)(vertex, info))
				{
					if (x < changedArea.left)
						changedArea.left = x;
					if (x > changedArea.right)
						changedArea.right = x;
					if (z < changedArea.top)
						changedArea.top = z;
					if (z > changedArea.bottom)
						changedArea.bottom = z;
				}
			}
			u += stepU;
			v += stepV;
		}
	}
}
#pragma code_seg()

#pragma code_seg(".text$00742440")
void cSTETerrain::ApplySquareBrush(int32_t x, int32_t z, float size, float angle, tBrushFunction function, uint32_t passes, tBrushContext &context, SC4Rect<int32_t> &bounds)
{
	int lastRow;
	int firstRow;
	tRotatedRect rect;
	int lastCells[257];
	int firstCells[257];
	ComputeRectAroundPoint(rect.corners, x * 16.0f, z * 16.0f, size, size, angle);
	ComputeSpansForRectangle(rect.corners, firstCells, lastCells, firstRow, lastRow);
	bounds.bottom = 0x80000000;
	bounds.right = 0x80000000;
	bounds.top = 0x7fffffff;
	bounds.left = 0x7fffffff;
	for (unsigned int i = 0; i < passes; ++i)
	{
		for (int row = firstRow; row <= lastRow; ++row)
		{
			int cell = row * vertexCountX + firstCells[row];
			for (int column = firstCells[row]; column <= lastCells[row]; ++column, ++cell)
			{
				if ((this->*function)(cell, context))
				{
					if (column < bounds.left)
						bounds.left = column;
					if (column > bounds.right)
						bounds.right = column;
					if (row < bounds.top)
						bounds.top = row;
					if (row > bounds.bottom)
						bounds.bottom = row;
				}
			}
		}
	}
}
#pragma code_seg()
