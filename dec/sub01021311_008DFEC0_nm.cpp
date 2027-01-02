// Software vertex stage of the driver: a cache of 32 x 4 transformed vertices (names inferred).
// The source file seems to be compiled without aliasing (/Oa): 008E05D0 of the same file is closer with it, and here
// stride, batchID and constantColor are read before the stores through set that stand above them in the text.
#pragma optimize("a", on)
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern const uint8_t g_lru8ACC6E0[][4];   // 0x00ACC6E0: next order of use [order][way]

struct sTransformedVertex        // 0x20 bytes
{
	float position[4];
	uint32_t color;              // +0x10
	uint32_t field_0x14;
	float u;                     // +0x18
	float v;                     // +0x1c
};

struct sVertexCacheSet           // 0xa8 bytes
{
	sTransformedVertex vertices[4];
	uint32_t indices[4];         // +0x80
	uint8_t clipFlags[4];        // +0x90
	uint32_t useOrder;           // +0x94
	uint32_t batchIDs[4];        // +0x98
};

void BlendColor(uint32_t *color, uint32_t other);   // 0x008DFAB0

class cVertexCache
{
public:
	uint32_t NextIndex();                                                  // 0x008DFB40
	uint8_t Transform(sTransformedVertex *vertex, const float *source);    // 0x008DFB90
	sTransformedVertex *GetNextVertex(uint8_t *clipFlags);                 // 0x008DFEC0

private:
	char pad_0x00[0x18];
	sVertexCacheSet *sets;       // +0x18
	uint32_t batchID;            // +0x1c
	char pad_0x20[0xb8 - 0x20];
	uint32_t vertexColor;        // +0xb8
	char pad_0xbc[0x14c - 0xbc];
	float matrix[4][4];          // +0x14c
	float depthOffset;           // +0x18c
	float depthScale;            // +0x190
	char pad_0x194[0x1a4 - 0x194];
	bool orthographic;           // +0x1a4
	uint32_t left, top, right, bottom;   // +0x1a8
	uint32_t maxInverseW;        // +0x1b8
	char pad_0x1bc[0x1cc - 0x1bc];
	uint32_t constantColor;      // +0x1cc
	char pad_0x1d0[0x0a];
	bool generateUV;             // +0x1da
	bool uvFromPosition;         // +0x1db
	float uvMatrix[2][4];        // +0x1dc
	float positionToUV[2][4];    // +0x1fc
	char pad_0x21c[4];
	uint32_t stride;             // +0x220
	char pad_0x224[4];
	const char *vertexData;      // +0x228
	char pad_0x22c[4];
	uint32_t colorOffset;        // +0x230
	char pad_0x234[0x250 - 0x234];
	uint32_t textureOffset;      // +0x250
};

// The bits of a float, compared as an integer.
static __forceinline uint32_t FloatBits(const float &value) { return reinterpret_cast<const uint32_t &>(value); }

extern const float g_largeInverseW[2];     // 0x00ACC6CC: for a w close to 0, by its sign

#pragma code_seg(".text$008DFB90")
// 0x008DFB90, visible callee body (written from the assembly, not byte-verified; the original is probably assembly).
// Transforms a vertex and returns its clip flags. cl has to see that it leaves ecx alone; the same
// body makes DrawPrimitives (0x008E07A0) exact.
uint8_t cVertexCache::Transform(sTransformedVertex *vertex, const float *source)
{
	float x = source[0], y = source[1], z = source[2];
	uint32_t outcode = 0;
	if (orthographic)
	{
		vertex->position[0] = matrix[0][0] * x + matrix[0][1] * y + matrix[0][2] * z + matrix[0][3];
		vertex->position[1] = matrix[1][0] * x + matrix[1][1] * y + matrix[1][2] * z + matrix[1][3];
		vertex->position[2] = matrix[2][0] * x + matrix[2][1] * y + matrix[2][2] * z + matrix[2][3];
		vertex->position[3] = 1.5f - vertex->position[2];
		uint32_t screenX = FloatBits(vertex->position[0]) + 0x80000000;
		uint32_t screenY = FloatBits(vertex->position[1]) + 0x80000000;
		outcode = outcode * 2 + (screenX - 1 < right);
		outcode = outcode * 2 + (screenX < left);
		outcode = outcode * 2 + (screenY - 1 < bottom);
		outcode = outcode * 2 + (screenY < top);
		outcode ^= 10;
		outcode = outcode * 2 + (0xbf7fffff < FloatBits(vertex->position[2]) + 0x80000000);
		outcode = outcode * 2 + (0xbf800000 < FloatBits(vertex->position[2]));
	}
	else
	{
		float w = matrix[3][0] * x + matrix[3][1] * y + matrix[3][2] * z + matrix[3][3];
		float inverseW = (FloatBits(w) & 0x7fffffff) < 0x20800000 ? g_largeInverseW[(static_cast<int>(FloatBits(w)) >> 31) + 1] : 1.0f / w;
		vertex->position[3] = inverseW;
		vertex->position[0] = (matrix[0][0] * x + matrix[0][1] * y + matrix[0][2] * z + matrix[0][3]) * inverseW;
		vertex->position[1] = (matrix[1][0] * x + matrix[1][1] * y + matrix[1][2] * z + matrix[1][3]) * inverseW;
		vertex->position[2] = depthScale * inverseW + depthOffset;
		uint32_t screenX = FloatBits(vertex->position[0]) + 0x80000000;
		uint32_t screenY = FloatBits(vertex->position[1]) + 0x80000000;
		outcode = outcode * 2 + (screenX - 1 < right);
		outcode = outcode * 2 + (screenX < left);
		outcode = outcode * 2 + (screenY - 1 < bottom);
		outcode = outcode * 2 + (screenY < top);
		outcode ^= 10;
		outcode = outcode * 2 + (0xbf7fffff < FloatBits(vertex->position[2]) + 0x80000000);
		outcode = outcode * 2 + (maxInverseW < FloatBits(vertex->position[3]));
		uint32_t behind = (static_cast<int>(FloatBits(vertex->position[3])) >> 31) & 0x111100;
		outcode = (outcode ^ behind) & (~(behind >> 4) | 0x111101);
	}
	const char *attributes = reinterpret_cast<const char *>(source);
	vertex->u = *reinterpret_cast<const float *>(attributes + textureOffset);
	vertex->v = *reinterpret_cast<const float *>(attributes + textureOffset + 4);
	vertex->color = *reinterpret_cast<const uint32_t *>(attributes + colorOffset) | vertexColor;
	return static_cast<uint8_t>(outcode);
}

#pragma code_seg(".text$008DFEC0")
// Returns the vertex of the next index, transformed. *clipFlags receives its clip flags.
sTransformedVertex *cVertexCache::GetNextVertex(uint8_t *clipFlags)
{
	uint32_t index = NextIndex();
	sVertexCacheSet *set = &sets[index & 31];
	for (int i = 0; i < 4; ++i)
	{
		if (index == set->indices[i] && set->batchIDs[i] == batchID)
		{
			set->useOrder = g_lru8ACC6E0[set->useOrder][i];
			*clipFlags = set->clipFlags[i];
			return &set->vertices[i];
		}
	}

	// replace the vertex that has not been used for the longest time
	uint32_t way = set->useOrder & 3;
	set->indices[way] = index;
	set->useOrder = g_lru8ACC6E0[set->useOrder][way];
	set->batchIDs[way] = batchID;
	const float *source = reinterpret_cast<const float *>(vertexData + index * stride);
	set->clipFlags[way] = Transform(&set->vertices[way], source);
	if (constantColor != 0xffffffff)
	{
		if (set->vertices[way].color == 0xffffffff)
			set->vertices[way].color = constantColor;
		else
			BlendColor(&set->vertices[way].color, constantColor);
	}
	if (generateUV)
	{
		if (uvFromPosition)
		{
			float u = positionToUV[0][2] * source[2];
			u += positionToUV[0][0] * source[0];
			u += positionToUV[0][1] * source[1];
			set->vertices[way].u = u + positionToUV[0][3];
			float v = positionToUV[1][2] * source[2];
			v += positionToUV[1][0] * source[0];
			v += positionToUV[1][1] * source[1];
			set->vertices[way].v = v + positionToUV[1][3];
		}
		else
		{
			float u = uvMatrix[0][0] * set->vertices[way].u + uvMatrix[0][1] * set->vertices[way].v + uvMatrix[0][2];
			set->vertices[way].v = uvMatrix[1][0] * set->vertices[way].u + uvMatrix[1][1] * set->vertices[way].v + uvMatrix[1][2];
			set->vertices[way].u = u;
		}
	}
	*clipFlags = set->clipFlags[way];
	return &set->vertices[way];
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: 68656c6c; model claude-opus-5-6
// exact: 008DFEC0 is byte-identical here. It needs the body of its callee 008DFB90 in front of it, and that body does not match.
// improves: 008DFEC0
