#include "cIGZIStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005D9FA0")
cIGZIStream &operator>>(cIGZIStream &stream, bool &value)
{
	uint8_t byte;
	stream.GetUint8(byte);
	value = byte != 0;
	return stream;
}
#pragma code_seg()
