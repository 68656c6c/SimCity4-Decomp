// flags: o2
// cSC4NetworkOccupant::Write (persistence interface at +8 of the object), the counterpart of Read 0x0061CC00. The helper names are inferred from their use here.
#include "cIGZOStream.h"
#include "cSC4NetworkOccupant.h"

// One corner of the quad or of a triangle. The index is an unsigned long and the counters are unsigned int, so cl makes a converted copy for each call; with
// the same type on both sides the loops come out differently.
inline const cSC4NetworkOccupant::tVertex &Corner_0061A190(const cSC4NetworkOccupant::tVertex *corners, const unsigned long &corner) { return corners[corner]; }

cIGZOStream &operator<<(cIGZOStream &stream, const cS3DTransform &transform);	// 0x005DA8C0
bool WriteObject_0061A190(cIGZOStream &stream, void *object);	// 0x005D9940

#pragma code_seg(".text$0061A190")
bool cSC4NetworkOccupant::Write(cIGZOStream &stream)
{
	stream.SetUint16(8);	// the version
	if (cSC4Occupant::Write(stream))
	{
		stream << transform;
		for (uint32_t corner = 0; corner < 4; ++corner)
		{
			stream.SetFloat32(Corner_0061A190(corners, corner).x);
			stream.SetFloat32(Corner_0061A190(corners, corner).y);
			stream.SetFloat32(Corner_0061A190(corners, corner).z);
			stream.SetFloat32(Corner_0061A190(corners, corner).u);
			stream.SetFloat32(Corner_0061A190(corners, corner).v);
			stream.SetUint8(Corner_0061A190(corners, corner).red);
			stream.SetUint8(Corner_0061A190(corners, corner).green);
			stream.SetUint8(Corner_0061A190(corners, corner).blue);
			stream.SetUint8(Corner_0061A190(corners, corner).alpha);
		}
		stream.SetUint32(quadTexture);
		stream.SetUint8(variation);
		stream.SetUint32(underTexture);
		stream.SetUint8(rotationAndFlip);
		edgeStore.Write(stream);

		uint32_t triangleCount = triangles.size();
		stream.SetUint32(triangleCount);
		for (uint32_t i = 0; i < triangleCount; ++i)
		{
			stream.SetUint32(triangles[i].texture);
			for (uint32_t j = 0; j < 3; ++j)
			{
				stream.SetFloat32(Corner_0061A190(triangles[i].vertices, j).x);
				stream.SetFloat32(Corner_0061A190(triangles[i].vertices, j).y);
				stream.SetFloat32(Corner_0061A190(triangles[i].vertices, j).z);
				stream.SetFloat32(Corner_0061A190(triangles[i].vertices, j).u);
				stream.SetFloat32(Corner_0061A190(triangles[i].vertices, j).v);
				stream.SetUint8(Corner_0061A190(triangles[i].vertices, j).red);
				stream.SetUint8(Corner_0061A190(triangles[i].vertices, j).green);
				stream.SetUint8(Corner_0061A190(triangles[i].vertices, j).blue);
				stream.SetUint8(Corner_0061A190(triangles[i].vertices, j).alpha);
			}
		}
		for (int axis = 0; axis < 3; ++axis)
		{
			stream.SetFloat32(minBound[axis]);
			stream.SetFloat32(maxBound[axis]);
		}

		stream.SetUint32(networkFlags);
		stream.SetUint32(pathIDOverride);
		WriteObject_0061A190(stream, pathInfo);
		stream.SetSint64(costOfDemolition);
	}
	return !stream.GetError();
}
#pragma code_seg()
