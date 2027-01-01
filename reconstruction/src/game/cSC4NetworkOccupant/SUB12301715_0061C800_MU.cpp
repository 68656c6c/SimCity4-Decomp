#include "cS3DVector2.h"
#include "cSC4NetworkOccupant.h"

inline void SetPosition_0061C800(cSC4NetworkOccupant::tVertex &vertex, float x, float y, float z)
{
	vertex.x = x;
	vertex.y = y;
	vertex.z = z;
}

inline void SetColor_0061C800(cSC4NetworkOccupant::tVertex &vertex, uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha)
{
	vertex.red = red;
	vertex.green = green;
	vertex.blue = blue;
	vertex.alpha = alpha;
}

// Appends one lit, white triangle with the given texture, then recomputes the bounds.

#pragma code_seg(".text$0061C800")
void cSC4NetworkOccupant::AddPart(const float vertices[3], const float texCoords[2], const uint32_t *indices, uint32_t textureID)
{
	const cS3DVector3 *positions = reinterpret_cast<const cS3DVector3 *>(vertices);
	const cS3DVector2 *coordinates = reinterpret_cast<const cS3DVector2 *>(texCoords);
	tTriangle triangle;
	triangle.texture = textureID;
	for (int k = 0; k < 3; k++) {
		SetPosition_0061C800(triangle.vertices[k], positions[indices[k]].x, positions[indices[k]].y, positions[indices[k]].z);
		triangle.vertices[k].u = coordinates[indices[k]].x;
		triangle.vertices[k].v = coordinates[indices[k]].y;
		SetColor_0061C800(triangle.vertices[k], 0xff, 0xff, 0xff, 0xff);
	}
	triangles.push_back(triangle);
	ComputeBoundingBox(&minBound, &maxBound);
	MarkLightingUpdateNeeded();
}
#pragma code_seg()
