#include "cGZPersistResourceKey.h"
#include "cIGZOStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA0A0")
cIGZOStream &operator<<(cIGZOStream &stream, const cGZPersistResourceKey &key)
{
	stream.SetUint32(key.type);
	stream.SetUint32(key.group);
	stream.SetUint32(key.instance);
	return stream;
}
#pragma code_seg()
