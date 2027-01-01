#include "cIGZIStream.h"
#include "GameVector.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DB9B0")
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<std::vector<uint8_t> > &rows)
{
	uint32_t rowCount, columnCount;
	stream.GetUint32(rowCount);
	stream.GetUint32(columnCount);
	if (rowCount < 1000000 && columnCount < 1000000)
	{
		ResizeVectorWithBody(rows, rowCount, std::vector<uint8_t>());   // 0x00461120
		for (uint32_t row = 0; row < rowCount; row++)
		{
			rows[row].resize(columnCount);
			for (uint32_t column = 0; column < columnCount; column++)
			{
				uint8_t value;
				stream.GetUint8(value);
				rows[row][column] = value;
			}
		}
	}
	return stream;
}
#pragma code_seg()
