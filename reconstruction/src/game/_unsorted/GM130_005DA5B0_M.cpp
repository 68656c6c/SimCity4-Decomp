#include "cIGZIStream.h"
#include "cS3DBox3.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA5B0")
cIGZIStream &operator>>(cIGZIStream &stream, cS3DBox3 &box)
{
	stream.GetFloat32(box.min.x);
	stream.GetFloat32(box.min.y);
	stream.GetFloat32(box.min.z);
	stream.GetFloat32(box.max.x);
	stream.GetFloat32(box.max.y);
	stream.GetFloat32(box.max.z);
	return stream;
}
#pragma code_seg()
