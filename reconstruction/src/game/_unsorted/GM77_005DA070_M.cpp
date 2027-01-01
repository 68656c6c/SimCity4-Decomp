#include "cGZPersistResourceKey.h"
#include "cIGZIStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA070")
cIGZIStream &operator>>(cIGZIStream &stream, cGZPersistResourceKey &key)
{
	stream.GetUint32(key.type);
	stream.GetUint32(key.group);
	stream.GetUint32(key.instance);
	return stream;
}
#pragma code_seg()
