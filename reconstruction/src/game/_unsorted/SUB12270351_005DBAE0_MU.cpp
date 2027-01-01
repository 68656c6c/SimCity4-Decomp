// reads a table of flags: the outer and the inner count, then one bool per entry
#include "cIGZIStream.h"
#include "GameVector.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DBAE0")
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<std::vector<bool> > &rows)
{
	uint32_t rowCount, columnCount;
	stream.GetUint32(rowCount);
	stream.GetUint32(columnCount);
	if (rowCount < 1000000 && columnCount < 1000000)
	{
		ResizeVectorWithBody(rows, rowCount, std::vector<bool>());   // 0x005DB940
		for (uint32_t row = 0; row < rowCount; row++)
		{
			rows[row].resize(columnCount);
			for (uint32_t column = 0; column < columnCount; column++)
			{
				bool value;
				stream.GetUint8(reinterpret_cast<uint8_t &>(value));
				rows[row][column] = value;
			}
		}
	}
	return stream;
}
#pragma code_seg()
