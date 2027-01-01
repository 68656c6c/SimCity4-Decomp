#include "cIGZIStream.h"
#include "cSC43DRender.h"

bool ReadObject_007C3180(cIGZIStream &stream, unsigned int id, void *object, int flags);   // 0x005D9730

#pragma code_seg(".text$007C3180")
bool cSC43DRender::Read(cIGZIStream &stream)
{
	unsigned short version;
	stream.GetUint16(version);
	if (version != 2)
		return false;
	stream.GetSint32(viewportWidth);
	stream.GetSint32(viewportHeight);
	for (int i = 0; i < 4; ++i)
		stream.GetSint32(drawCorners[i]);
	ReadObject_007C3180(stream, 0xc9c628ec, &cameraControl, 0);
	stream.GetUint32(field_0x90);
	stream.GetUint32(field_0x94);
	stream.GetSint32(currentView);
	return !stream.GetError();
}
#pragma code_seg()
