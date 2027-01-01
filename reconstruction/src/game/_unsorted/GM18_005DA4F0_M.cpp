#include "cIGZIStream.h"
#include "cS3DVector2.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA4F0")
cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector2 &vector)
{
	stream.GetFloat32(vector.x);
	stream.GetFloat32(vector.y);
	return stream;
}
#pragma code_seg()
