#include "cIGZIStream.h"
#include "cS3DTransform.h"
#include "SC4LoadSave.h"

extern float DAT_00b23044_005DA710;

// Reads a byte of flags, then the rotation, the position and the scale that it announces.
#pragma code_seg(".text$005DA710")
cIGZIStream &operator>>(cIGZIStream &stream, cS3DTransform &transform)
{
	uint8_t present;
	stream.GetUint8(present);
	transform.Reset();
	if (present & cS3DTransform::kRotated)
	{
		cS3DMatrix3 rotation(DAT_00b23044_005DA710);
		stream >> rotation;
		transform.SetRotation(rotation);
	}
	if (present & cS3DTransform::kTranslated)
	{
		cS3DVector3 position(DAT_00b23044_005DA710);
		stream.GetFloat32(position.x);
		stream.GetFloat32(position.y);
		stream.GetFloat32(position.z);
		transform.SetPosition(position);
	}
	if (present & cS3DTransform::kScaled)
	{
		float scale;
		stream.GetFloat32(scale);
		transform.SetScale(scale);
	}
	return stream;
}
#pragma code_seg()
