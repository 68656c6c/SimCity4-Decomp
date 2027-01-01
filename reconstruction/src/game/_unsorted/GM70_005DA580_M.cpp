#include "cIGZOStream.h"
#include "cS3DVector3.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA580")
cIGZOStream &operator<<(cIGZOStream &stream, const cS3DVector3 &vector)
{
	stream.SetFloat32(vector.x);
	stream.SetFloat32(vector.y);
	stream.SetFloat32(vector.z);
	return stream;
}
#pragma code_seg()
