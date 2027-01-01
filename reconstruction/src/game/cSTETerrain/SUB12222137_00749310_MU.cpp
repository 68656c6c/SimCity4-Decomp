#include "cRZRandom.h"
#include "cS3DMatrix3.h"
#include "cS3DTransform.h"
#include "cSTETerrain.h"

inline void SetColumn(cS3DMatrix3 &matrix, int i, float x, float y, float z) { matrix.rows[0][i] = x; matrix.rows[1][i] = y; matrix.rows[2][i] = z; }
__forceinline void SetPosition(cS3DTransform &transform, const cS3DVector3 &newPosition)
{ transform.position.Set(newPosition.x, newPosition.y, newPosition.z); transform.changeFlags |= cS3DTransform::kTranslated; ++transform.changeCount; }

class cEffect_00749310
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04();
	virtual unsigned int Release();                     // +0x08
	virtual void vfn_0x0c(int value);
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void SetTransform(const cS3DTransform &transform);   // +0x20
};
class cEffectManager_00749310
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool CreateEffect(unsigned int groupId, unsigned int instanceId, cEffect_00749310 **effect);   // +0x18
};
extern cRZRandom gFloraRandom_00749310;                          // 0xB4BC78
typedef std::map<unsigned int, unsigned int> tCellCountMap_00749310;

static const float kCellSize = 16.0f;
#pragma code_seg(".text$00749310")
// places the effect of the brush component at a random point of the cell while the cell has room for more (the names of the effect classes are inferred)
bool cSTETerrain::BrushFnPlaceEffect(int32_t index, const tBrushContext &context)
{
	if (!context.component || context.value == context.component->emptyValue)
		return false;
	unsigned int x = index % vertexCountX;
	unsigned int z = index / vertexCountX;
	unsigned int key = z * vertexCountX + x;
	cEffect_00749310 *effect;
	unsigned int *count;
	tCellCountMap_00749310::iterator it = placedPerCell.find(key);
	if (it != placedPerCell.end())
		count = &it->second;
	else
		count = &placedPerCell.insert(tCellCountMap_00749310::value_type(key, 0)).first->second;
	if (*count <= context.component->maxPerCell)
	{
		if (reinterpret_cast<cEffectManager_00749310 *>(field_0xfc)->CreateEffect(context.component->effectGroupID, context.component->effectInstanceID, &effect))
		{
			float minX = static_cast<int>(x) * kCellSize;
			++*count;
			cS3DTransform transform;
			float minZ = static_cast<int>(z) * kCellSize;
			float maxX = minX + kCellSize;
			float maxZ = minZ + kCellSize;
			if (maxX > sizeX)
				maxX = sizeX;
			if (maxZ > sizeZ)
				maxZ = sizeZ;
			cS3DVector3 position;
			position.x = static_cast<float>(gFloraRandom_00749310.RandomDoubleRangeUniform(minX, maxX));
			position.z = static_cast<float>(gFloraRandom_00749310.RandomDoubleRangeUniform(minZ, maxZ));
			position.y = GetAltitude(position.x, position.z);
			if (position.y < seaLevel)
				position.y = seaLevel;
			SetPosition(transform, position);
			effect->SetTransform(transform);
			effect->vfn_0x0c(0);
			effect->Release();
		}
	}
	return false;
}
#pragma code_seg()
