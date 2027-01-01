#include "cIGZIStream.h"
#include "GameVector.h"
#include "RandomIterator.h"

#pragma code_seg(".text$005DB280")
cIGZIStream &operator>>(cIGZIStream &stream, RandomIterator &iterator)
{
	stream.GetSint8((int8_t &)iterator.mState);
	stream.GetSint8((int8_t &)iterator.mbUseStep);
	stream.GetUint8((uint8_t &)iterator.mbRectChanged);
	SC4Rect<int32_t> &area = iterator.mRect;
	stream.GetSint32(area.left);
	stream.GetSint32(area.top);
	stream.GetSint32(area.right);
	stream.GetSint32(area.bottom);
	stream.GetSint32(iterator.mCellCount);
	uint32_t count;
	stream.GetUint32(count);
	ResizeVector(iterator.mCells, count, uint16_t());
	for (uint32_t i = 0; i < count; i++)
		stream.GetUint16(iterator.mCells[i]);
	stream.GetSint32(iterator.mIndex);
	stream.GetSint32(iterator.mCurrent);
	stream.GetSint32(iterator.mStep);
	return stream;
}
#pragma code_seg()
