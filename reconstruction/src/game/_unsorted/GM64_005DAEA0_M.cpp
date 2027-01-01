#include "cIGZOStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DAEA0")
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<uint32_t> &values)
{
	stream.SetUint32(values.size());
	int count = values.size();
	for (int i = 0; i < count; i++)
		stream.SetUint32(values[i]);
	return stream;
}
#pragma code_seg()
