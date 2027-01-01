#include "cIGZIStream.h"
#include "cS3DMatrix3.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA650")
cIGZIStream &operator>>(cIGZIStream &stream, cS3DMatrix3 &matrix)
{
	for (int row = 0; row < 3; row++)
		for (int column = 0; column < 3; column++)
			stream.GetFloat32(matrix.rows[row][column]);
	return stream;
}
#pragma code_seg()
