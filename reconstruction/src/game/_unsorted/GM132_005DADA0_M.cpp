#include "cIGZOStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DADA0")
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<uint8_t> &values)
{
	stream.SetUint32(values.size());
	int count = values.size();
	for (int i = 0; i < count; i++)
		stream.SetUint8(values[i]);
	return stream;
}
#pragma code_seg()
