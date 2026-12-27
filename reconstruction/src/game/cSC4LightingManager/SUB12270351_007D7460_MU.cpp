// cSC4LightingManager_007D7460::GetColor (vtable 0x00ABB530, slot 23): the light color for a surface normal, either from the lighting
// image or from the ambient, sun and sky colors.
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct cS3DVector3_007D7460
{
	float x, y, z;
	float &operator[](int i) { return (&x)[i]; }
	const float &operator[](int i) const { return (&x)[i]; }
	cS3DVector3_007D7460() {}
	// by reference: the rotated x and z stay in the two component vector and the normal still gets its own slot
	cS3DVector3_007D7460(const float &ax, const float &ay, const float &az) : x(ax), y(ay), z(az) {}
	cS3DVector3_007D7460(const cS3DVector3_007D7460 &o) : x(o[0]), y(o[1]), z(o[2]) {}
	cS3DVector3_007D7460 &operator=(const cS3DVector3_007D7460 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
	float Dot(const cS3DVector3_007D7460 &o) const { return x * o[0] + y * o[1] + z * o[2]; }
	cS3DVector3_007D7460 operator*(float factor) const { return cS3DVector3_007D7460(x * factor, y * factor, z * factor); }
	cS3DVector3_007D7460 &operator+=(const cS3DVector3_007D7460 &o) { x += o[0]; y += o[1]; z += o[2]; return *this; }
};

struct cS3DVector2_007D7460
{
	float x, y;
	cS3DVector2_007D7460(float ax, float ay) : x(ax), y(ay) {}
};
struct cS3DMatrix2_007D7460
{
	float rows[2][2];
	cS3DVector2_007D7460 operator*(const cS3DVector2_007D7460 &v) const
	{
		return cS3DVector2_007D7460(rows[0][0] * v.x + rows[0][1] * v.y, rows[1][0] * v.x + rows[1][1] * v.y);
	}
};

struct cPixel_007D7460
{
	uint8_t blue, green, red, alpha;
};
struct cLightingImage_007D7460                                              // names from the use here
{
	const cPixel_007D7460 *pixels;
	int field_0x04, field_0x08;
	uint32_t width, height;                                    // +0x0c
	uint32_t stride;                                           // +0x14, in pixels
};

// Nearest integer, halves go up. 12582912 is 1.5 * 2^23: the sum has the integer in its low mantissa bits.
// codegen-only: __forceinline, plain inline stays a call here (0.398 against 0.025)
__forceinline int RoundToInt_007D7460(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&biased) - 0x4b400000;
	if (value == result + 1)
		++result;
	return result;
}

extern bool DAT_00b0dc54_007D7460;                                          // use the lighting image
extern cS3DVector3_007D7460 DAT_00b0dce0_007D7460;                                   // ambient color
extern cS3DVector3_007D7460 DAT_00b0dd04_007D7460;                                   // sun color
extern cS3DVector3_007D7460 DAT_00b0dd10_007D7460;                                   // sky color

#define SLOT_007D7460(n) virtual void vfn_0x##n();   // slots are named after their vtable offset
#define SLOT4_007D7460(n) SLOT_007D7460(n##0) SLOT_007D7460(n##4) SLOT_007D7460(n##8) SLOT_007D7460(n##c)
class cSC4LightingManager_007D7460
{
public:
	SLOT4_007D7460(0) SLOT4_007D7460(1) SLOT4_007D7460(2) SLOT4_007D7460(3) SLOT4_007D7460(4) SLOT_007D7460(50) SLOT_007D7460(54) SLOT_007D7460(58)
	virtual cS3DVector3_007D7460 GetColor(const cS3DVector3_007D7460 &surfaceNormal);   // +0x5c

private:
	char pad_0x004[0x4c - 4];
	cS3DVector3_007D7460 skyDirection;                                  // +0x4c
	cS3DVector3_007D7460 sunDirection;                                  // +0x58
	char pad_0x064[0x7c - 0x64];
	cS3DMatrix2_007D7460 rotation;                                      // +0x7c, about the y axis
	char pad_0x08c[0xc4 - 0x8c];
	cLightingImage_007D7460 *lightingImage;                             // +0xc4
};

#pragma code_seg(".text$007D7460")
cS3DVector3_007D7460 cSC4LightingManager_007D7460::GetColor(const cS3DVector3_007D7460 &surfaceNormal)
{
	cS3DVector2_007D7460 rotated = rotation * cS3DVector2_007D7460(surfaceNormal[0], surfaceNormal[2]);
	cS3DVector3_007D7460 normal(rotated.x, surfaceNormal[1], rotated.y);
	cS3DVector3_007D7460 color;
	if (DAT_00b0dc54_007D7460 && lightingImage)
	{
		const cLightingImage_007D7460 *image = lightingImage;
		uint32_t width = image->width;
		uint32_t height = image->height;
		uint32_t column = RoundToInt_007D7460((normal[0] + 1.0) * width * 0.5);
		uint32_t row = RoundToInt_007D7460((normal[2] + 1.0) * height * 0.5);
		column = column < width ? column : width - 1;
		row = row < height ? row : height - 1;
		cPixel_007D7460 pixel = image->pixels[row * image->stride + column];
		color[0] = pixel.red * (1.0f / 255.0f);
		color[1] = pixel.green * (1.0f / 255.0f);
		color[2] = pixel.blue * (1.0f / 255.0f);
	}
	else
	{
		color = DAT_00b0dce0_007D7460;
		float sun = sunDirection.Dot(normal);
		if (sun > 0.0)
		{
			color = DAT_00b0dd04_007D7460 * sun;
			color += DAT_00b0dce0_007D7460;
		}
		float sky = skyDirection.Dot(normal);
		if (sky > 0.0)
			color += DAT_00b0dd10_007D7460 * sky;
	}
	if (color[0] > 1.0)
		color[0] = 1.0f;
	if (color[1] > 1.0)
		color[1] = 1.0f;
	if (color[2] > 1.0)
		color[2] = 1.0f;
	return color;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
