// flags: o2
// cSC4NetworkOccupant::Read (persistence interface at +8 of the object). The helper names are inferred from their use here.
#include <vector>
#include "cIGZIStream.h"
#include "cSC4NetworkOccupant.h"

// The game's resize takes the fill value by reference (0x0061CAF0, two arguments, pointer to the value).
template <class T> class cGameVector_0061CC00 : public std::vector<T>
{
public:
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
	void resize(size_type count) { resize(count, T()); }
};

void ReadTransformOld_005DA930_0061CC00(cIGZIStream &stream, cS3DTransform &transform);
void ReadTransform_005DA710_0061CC00(cIGZIStream &stream, cS3DTransform &transform);
uint32_t ConvertNetworkFlags_006191A0_0061CC00(uint32_t flags);
bool ReadObject_005D9820_0061CC00(cIGZIStream &stream, uint32_t riid, void **object);

// floor(value) from the integer bits of a biased float
inline int FloorToInt_0061CC00(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int low = *reinterpret_cast<int *>(&biased) - 0x4b400000;
	int high = low + 1;
	if ((float)high == value)
		low = high;
	return low;
}

#pragma code_seg(".text$0061CC00")
bool cSC4NetworkOccupant::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version < 4)
		return false;
	if (cSC4Occupant::Read(stream))
	{
		if (version < 5)
			ReadTransformOld_005DA930_0061CC00(stream, transform);
		else
			ReadTransform_005DA710_0061CC00(stream, transform);
		for (int corner = 0; corner < 4; ++corner)
		{
			stream.GetFloat32(corners[corner].x);
			stream.GetFloat32(corners[corner].y);
			stream.GetFloat32(corners[corner].z);
			stream.GetFloat32(corners[corner].u);
			stream.GetFloat32(corners[corner].v);
			stream.GetUint8(corners[corner].red);
			stream.GetUint8(corners[corner].green);
			stream.GetUint8(corners[corner].blue);
			stream.GetUint8(corners[corner].alpha);
		}
		stream.GetUint32(quadTexture);
		stream.GetUint8(variation);
		stream.GetUint32(underTexture);
		stream.GetUint8(rotationAndFlip);
		edgeStore.Read(stream);

		uint32_t triangleCount;
		stream.GetUint32(triangleCount);
		static_cast<cGameVector_0061CC00<tTriangle> &>(triangles).resize(triangleCount);
		for (uint32_t i = 0; i < triangleCount; ++i)
		{
			stream.GetUint32(triangles[i].texture);
			for (uint32_t j = 0; j < 3; ++j)
			{
				stream.GetFloat32(triangles[i].vertices[j].x);
				stream.GetFloat32(triangles[i].vertices[j].y);
				stream.GetFloat32(triangles[i].vertices[j].z);
				stream.GetFloat32(triangles[i].vertices[j].u);
				stream.GetFloat32(triangles[i].vertices[j].v);
				stream.GetUint8(triangles[i].vertices[j].red);
				stream.GetUint8(triangles[i].vertices[j].green);
				stream.GetUint8(triangles[i].vertices[j].blue);
				stream.GetUint8(triangles[i].vertices[j].alpha);
				triangles[i].vertices[j].alpha = 0xff;
			}
		}
		for (int axis = 0; axis < 3; ++axis)
		{
			stream.GetFloat32(minBound[axis]);
			stream.GetFloat32(maxBound[axis]);
		}

		stream.GetUint32(networkFlags);
		if (version < 6)
			networkFlags = ConvertNetworkFlags_006191A0_0061CC00(networkFlags);
		networkFlags &= 0xffff1fff;
		stream.GetUint32(pathIDOverride);
		if (pathIDOverride)
		{
			if (version < 7)
			{
				// Old versions stored the anchor position relative to the centre of the tile.
				float offsetX, offsetZ;
				stream.GetFloat32(offsetX);
				stream.GetFloat32(offsetZ);
				int x = FloorToInt_0061CC00(((corners[2].x + corners[0].x) * 0.5f + offsetX) * 0.0625f);
				int z = FloorToInt_0061CC00(((corners[2].z + corners[0].z) * 0.5f + offsetZ) * 0.0625f);
				SetComplexPieceOrigin(x, z);
			}
			if (version < 8)
				SetRetrofitFlag(true);
		}
		ReadObject_005D9820_0061CC00(stream, 0xa9667793, reinterpret_cast<void **>(&pathInfo));
		stream.GetSint64(costOfDemolition);

		SC4DrawAttributes attributes = GetDrawAttributes();
		if (corners[0].alpha != 0xff || (attributes.flags & 2))
		{
			attributes.flags &= ~2;
			for (int corner = 0; corner < 4; ++corner)
				corners[corner].alpha = 0xff;
			attributes.opacity = corners[0].alpha * (1.0f / 255.0f);
			SetDrawAttributes(attributes);
		}
	}
	return !stream.GetError();
}
#pragma code_seg()
