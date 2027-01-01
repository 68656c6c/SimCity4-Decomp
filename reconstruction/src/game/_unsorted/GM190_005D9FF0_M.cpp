#include "cIGZIStream.h"
#include "cRZRect.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005D9FF0")
cIGZIStream &operator>>(cIGZIStream &stream, cRZRect &rect)
{
	stream.GetSint32(rect.left);
	stream.GetSint32(rect.top);
	stream.GetSint32(rect.right);
	stream.GetSint32(rect.bottom);
	return stream;
}
#pragma code_seg()
