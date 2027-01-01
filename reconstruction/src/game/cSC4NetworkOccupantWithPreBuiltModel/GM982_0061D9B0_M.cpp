#include "cIGZIStream.h"
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D9B0")
bool cSC4NetworkOccupantWithPreBuiltModel::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version < 3 || version > 4) return false;
	if (cSC4NetworkOccupant::Read(stream)) {
		stream.GetFloat32(modelOffset[0]);
		stream.GetFloat32(modelOffset[1]);
		stream.GetFloat32(modelOffset[2]);
		uint32_t unused;	// version 3 has seven values more
		if (version < 4) {
			stream.GetUint32(unused); stream.GetUint32(unused); stream.GetUint32(unused);
			stream.GetUint32(unused); stream.GetUint32(unused); stream.GetUint32(unused);
		}
		stream.GetUint32(shadowTexture);
		stream.GetUint8(shadowRotationAndFlip);
		stream.GetUint32(supportModelID);
		if (supportModelID) {
			stream.GetFloat32(supportAngle);
			stream.GetFloat32(supportOffset.x);
			stream.GetFloat32(supportOffset.y);
			stream.GetFloat32(supportOffset.z);
		}
		if (version < 4) stream.GetUint32(unused);
	}
	return !stream.GetError();
}
#pragma code_seg()
