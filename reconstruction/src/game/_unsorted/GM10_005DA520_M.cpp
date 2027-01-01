#include "cIGZOStream.h"
#include "cS3DVector2.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA520")
cIGZOStream &operator<<(cIGZOStream &stream, const cS3DVector2 &vector)
{
	stream.SetFloat32(vector.x);
	stream.SetFloat32(vector.y);
	return stream;
}
#pragma code_seg()
