#include "cIGZIStream.h"
#include "cS3DVector3.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA550")
cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector3 &vector)
{
	stream.GetFloat32(vector.x);
	stream.GetFloat32(vector.y);
	stream.GetFloat32(vector.z);
	return stream;
}
#pragma code_seg()
