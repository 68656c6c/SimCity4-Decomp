#include <vector>
#include <algorithm>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class cISC4WeatherField_007283D0   // the slots used here
{
public:
	virtual void vfn_0x00_007283D0(); virtual void vfn_0x04_007283D0(); virtual void vfn_0x08_007283D0(); virtual void vfn_0x0c_007283D0();
	virtual void vfn_0x10_007283D0(); virtual void vfn_0x14_007283D0(); virtual void vfn_0x18_007283D0(); virtual void vfn_0x1c_007283D0();
	virtual void vfn_0x20_007283D0(); virtual void vfn_0x24_007283D0(); virtual void vfn_0x28_007283D0(); virtual void vfn_0x2c_007283D0();
	virtual void vfn_0x30_007283D0();
	virtual float GetValue(float x, float z);   // +0x34
	virtual void vfn_0x38_007283D0(); virtual void vfn_0x3c_007283D0(); virtual void vfn_0x40_007283D0(); virtual void vfn_0x44_007283D0();
	virtual void vfn_0x48_007283D0(); virtual void vfn_0x4c_007283D0(); virtual void vfn_0x50_007283D0(); virtual void vfn_0x54_007283D0();
	virtual void vfn_0x58_007283D0(); virtual void vfn_0x5c_007283D0(); virtual void vfn_0x60_007283D0(); virtual void vfn_0x64_007283D0();
	virtual void vfn_0x68_007283D0(); virtual void vfn_0x6c_007283D0(); virtual void vfn_0x70_007283D0();
	virtual float GetThreshold();               // +0x74
};
struct cCellRect_007283D0
{
	uint32_t left, top, right, bottom;
	cCellRect_007283D0(uint32_t l, uint32_t t, uint32_t r, uint32_t b) : left(l), top(t), right(r), bottom(b) {}
};

// Covers the cells whose value is at or below the threshold with rectangles of at least the given size.
#pragma code_seg(".text$007283D0")
bool FindRectangles_007283D0(cISC4WeatherField_007283D0 *field, std::vector<cCellRect_007283D0> &rects, uint32_t sizeA, uint32_t sizeB,
	uint32_t width, uint32_t height, uint32_t stepX, uint32_t stepZ, const cCellRect_007283D0 *region)
{
	uint8_t used[256][256];
	uint32_t shortSide = std::min(sizeA, sizeB);
	uint32_t longSide = std::max(sizeA, sizeB);
	uint32_t x0 = region ? region->left : 0;
	uint32_t z0 = region ? region->top : 0;
	uint32_t x1 = region ? region->right : width - shortSide + 1;
	uint32_t z1 = region ? region->bottom : height - shortSide + 1;
	float threshold = field->GetThreshold();
	rects.erase(rects.begin(), rects.end());
	for (uint32_t clearX = x0; clearX < width; ++clearX)
	{
		for (uint32_t clearZ = x0; clearZ < height; ++clearZ)   // the original starts both at x0, not at z0
			used[clearX][clearZ] = 0;
	}
	for (uint32_t z = z0; z < z1; ++z)
	{
		for (uint32_t x = x0; x < x1; ++x)
		{
			if (used[x][z] != 0)
				continue;
			if (field->GetValue((float)(x * stepX), (float)(z * stepZ)) <= threshold)
			{
				uint32_t left = x;
				uint32_t right = x;
				while (right < width && used[right][z] == 0 && field->GetValue((float)(right * stepX), (float)(z * stepZ)) <= threshold)
					++right;
				uint32_t lastLeft = left;
				uint32_t lastRight = right;
				if (right - x >= shortSide)
				{
					uint32_t row = z;
					uint32_t bottom = height;
					for (; row < height; ++row)
					{
						bool found = false;
						for (uint32_t column = left; column < right; ++column)
						{
							if (field->GetValue((float)(column * stepX), (float)(row * stepZ)) <= threshold && used[column][row] == 0)
								found = true;
							else if (found)
							{
								right = column;
								break;
							}
							else
								++left;
						}
						if (right - left < shortSide)
						{
							bottom = row;
							left = lastLeft;
							right = lastRight;
							break;
						}
						lastLeft = left;
						lastRight = right;
					}
					uint32_t rectWidth = right - left;
					uint32_t rectHeight = bottom - z;
					uint32_t rectShort = std::min(rectWidth, rectHeight);
					uint32_t rectLong = std::max(rectWidth, rectHeight);
					if (rectShort >= shortSide && rectLong >= longSide)
					{
						for (uint32_t markX = left; markX < right; ++markX)
						{
							for (uint32_t markZ = z; markZ < bottom; ++markZ)
								used[markX][markZ] = 1;
						}
						rects.push_back(cCellRect_007283D0(left, z, right, bottom));
					}
				}
			}
		}
	}
	return rects.begin() != rects.end();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// fixes-bug: the clearing loop of the recorded draft starts at x1 instead of x0
