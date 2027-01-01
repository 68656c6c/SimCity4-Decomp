#include "cIGZOStream.h"
#include "RandomIterator.h"

#pragma code_seg(".text$005DAB70")
cIGZOStream &operator<<(cIGZOStream &stream, const RandomIterator &iterator)
{
	stream.SetSint8(iterator.mState);
	stream.SetSint8(iterator.mbUseStep);
	stream.SetUint8(iterator.mbRectChanged);
	stream.SetSint32(iterator.mRect.left);
	stream.SetSint32(iterator.mRect.top);
	stream.SetSint32(iterator.mRect.right);
	stream.SetSint32(iterator.mRect.bottom);
	stream.SetSint32(iterator.mCellCount);
	stream.SetUint32(iterator.mCells.size());
	uint32_t count = iterator.mCells.size();
	for (uint32_t i = 0; i < count; i++)
		stream.SetUint16(iterator.mCells[i]);
	stream.SetSint32(iterator.mIndex);
	stream.SetSint32(iterator.mCurrent);
	stream.SetSint32(iterator.mStep);
	return stream;
}
#pragma code_seg()
