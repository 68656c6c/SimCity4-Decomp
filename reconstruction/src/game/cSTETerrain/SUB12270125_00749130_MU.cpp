#include "cGZPersistResourceKey.h"
#include "cRZRandom.h"
#include "cSTETerrain.h"

struct cPoint2_00749130                                          // x and z of a terrain position
{
	cPoint2_00749130() : x(0.0f), z(0.0f) {}
	float x, z;
};
class cISTEModelManager_00749130                                 // the name is a guess
{
public:
	virtual void vfn_0x00_00749130(); virtual void vfn_0x04_00749130(); virtual void vfn_0x08_00749130(); virtual void vfn_0x0c_00749130();
	virtual void vfn_0x10_00749130();
	virtual void AddModel(const cGZPersistResourceKey &model, const cPoint2_00749130 &position, float strength, float turn);   // +0x14
};
extern cRZRandom gFloraRandom_00749130;                          // 0x00B4BC78
typedef std::map<uint32_t, uint32_t> tCellCountMap_00749130;

static const float kCellSize = 16.0f;

// adds a model at a random point of the cell when the cell still has room for this type of flora
#pragma code_seg(".text$00749130")
bool cSTETerrain::BrushFnPaint(int32_t index, const tBrushContext &context)
{
	if (!field_0xf8 || !context.component || !context.value)
		return false;
	uint32_t x = index % vertexCountX;
	uint32_t z = index / vertexCountX;
	if (x >= cellCountX || z >= cellCountZ)
		return false;
	uint32_t key = z * vertexCountX + x;
	uint32_t *count;
	tCellCountMap_00749130::iterator it = placedPerCell.find(key);
	if (it != placedPerCell.end())
		count = &it->second;
	else
		count = &placedPerCell.insert(tCellCountMap_00749130::value_type(key, 0)).first->second;
	if (*count > context.component->maxPerCell)
		return false;
	++*count;
	cGZPersistResourceKey model(0x7ab50e44, 0x891b0e1a, context.component->modelID);
	cPoint2_00749130 position;
	float turn = context.component->maxTurn > 0.0f ? static_cast<float>(gFloraRandom_00749130.RandomDoubleRangeUniform(0.0, context.component->maxTurn)) : 0.0f;
	float minX = static_cast<int>(x) * kCellSize;
	float minZ = static_cast<int>(z) * kCellSize;
	float maxX = minX + kCellSize;
	float maxZ = minZ + kCellSize;
	if (maxX > sizeX)
		maxX = sizeX;
	if (maxZ > sizeZ)
		maxZ = sizeZ;
	position.x = static_cast<float>(gFloraRandom_00749130.RandomDoubleRangeUniform(minX, maxX));
	position.z = static_cast<float>(gFloraRandom_00749130.RandomDoubleRangeUniform(minZ, maxZ));
	reinterpret_cast<cISTEModelManager_00749130 *>(field_0xf8)->AddModel(model, position, context.strength, turn);
	return false;
}
#pragma code_seg()
