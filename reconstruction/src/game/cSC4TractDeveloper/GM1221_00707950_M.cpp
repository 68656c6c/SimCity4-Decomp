#include "cIGZIStream.h"
#include "cSC4TractDeveloper.h"
#include "GameVector.h"

cIGZIStream &operator>>(cIGZIStream &stream, bool &value);   // 0x005D9FA0

#pragma code_seg(".text$00707950")
bool cSC4TractDeveloper::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 3)
		return false;
	stream.GetSint32(reinterpret_cast<int32_t &>(mCurrentStyleIndex));
	stream.GetSint32(mYearsSinceStyleChange);
	if (2 <= version)
	{
		uint32_t count;
		stream >> mbUseOneStyleAtATime;
		stream.GetUint32(count);
		ResizeVector(mActiveStyles, count, 0u);
		for (uint32_t i = 0; i < count; ++i)
			stream.GetUint32(mActiveStyles[i]);
	}
	else
	{
		mbUseOneStyleAtATime = true;
		ResizeVector(mActiveStyles, 3, 0u);
		mActiveStyles[0] = 0x2000;
		mActiveStyles[1] = 0x2001;
		mActiveStyles[2] = 0x2002;
	}
	if (version >= 3)
		stream.GetSint32(mYearsBetweenStyleChanges);
	return !stream.GetError();
}
#pragma code_seg()
