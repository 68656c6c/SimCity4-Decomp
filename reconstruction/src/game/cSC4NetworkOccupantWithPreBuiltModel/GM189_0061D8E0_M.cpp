#include "cIGZOStream.h"
#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D8E0")
bool cSC4NetworkOccupantWithPreBuiltModel::Write(cIGZOStream &stream)
{
	stream.SetUint16(4);	// the version
	if (cSC4NetworkOccupant::Write(stream)) {
		stream.SetFloat32(modelOffset[0]);
		stream.SetFloat32(modelOffset[1]);
		stream.SetFloat32(modelOffset[2]);
		stream.SetUint32(shadowTexture);
		stream.SetUint8(shadowRotationAndFlip);
		stream.SetUint32(supportModelID);
		if (supportModelID) {
			stream.SetFloat32(supportAngle);
			stream.SetFloat32(supportOffset.x);
			stream.SetFloat32(supportOffset.y);
			stream.SetFloat32(supportOffset.z);
		}
	}
	return !stream.GetError();
}
#pragma code_seg()
