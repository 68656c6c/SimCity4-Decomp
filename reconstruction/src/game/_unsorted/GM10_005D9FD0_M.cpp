#include "cIGZOStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005D9FD0")
cIGZOStream &operator<<(cIGZOStream &stream, bool value)
{
	stream.SetUint8(value);
	return stream;
}
#pragma code_seg()
