#include "cIGZOStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DAC40")
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<std::vector<bool> > &rows)
{
	stream.SetUint32(rows.size());
	stream.SetUint32(rows.size() ? rows[0].size() : 0);
	int count = rows.size();   // also taken for the number of columns
	for (int row = 0; row < count; row++)
		for (int column = 0; column < count; column++)
			stream.SetUint8(rows[row][column]);
	return stream;
}
#pragma code_seg()
