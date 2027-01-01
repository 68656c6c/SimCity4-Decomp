#include "cIGZOStream.h"
#include "cRZRect.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA030")
cIGZOStream &operator<<(cIGZOStream &stream, const cRZRect &rect)
{
	stream.SetSint32(rect.left);
	stream.SetSint32(rect.top);
	stream.SetSint32(rect.right);
	stream.SetSint32(rect.bottom);
	return stream;
}
#pragma code_seg()
