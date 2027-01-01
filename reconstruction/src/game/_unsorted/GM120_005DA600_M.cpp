#include "cIGZOStream.h"
#include "cS3DBox3.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA600")
cIGZOStream &operator<<(cIGZOStream &stream, const cS3DBox3 &box)
{
	stream.SetFloat32(box.min.x);
	stream.SetFloat32(box.min.y);
	stream.SetFloat32(box.min.z);
	stream.SetFloat32(box.max.x);
	stream.SetFloat32(box.max.y);
	stream.SetFloat32(box.max.z);
	return stream;
}
#pragma code_seg()
