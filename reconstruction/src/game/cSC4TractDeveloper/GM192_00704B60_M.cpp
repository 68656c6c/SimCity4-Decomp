#include "cIGZOStream.h"
#include "cSC4TractDeveloper.h"

cIGZOStream &operator<<(cIGZOStream &stream, bool value);   // 0x005D9FD0

#pragma code_seg(".text$00704B60")
bool cSC4TractDeveloper::Write(cIGZOStream &stream)
{
	stream.SetUint16(3);   // version
	stream.SetSint32(mCurrentStyleIndex);
	stream.SetSint32(mYearsSinceStyleChange);
	stream << mbUseOneStyleAtATime;
	uint32_t count = mActiveStyles.size();
	stream.SetUint32(count);
	for (uint32_t i = 0; i < count; i++)
		stream.SetUint32(mActiveStyles[i]);
	stream.SetSint32(mYearsBetweenStyleChanges);
	return !stream.GetError();
}
#pragma code_seg()
