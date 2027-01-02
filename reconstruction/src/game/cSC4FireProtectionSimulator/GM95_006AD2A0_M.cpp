#include "cIGZIStream.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD2A0")
bool cSC4FireProtectionSimulator::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 3)
		return false;

	isLoaded = true;
	cSC4ProtectionSimulator::Read(stream);
	if (version > 2)
		SC4ReadGZSerializable(stream, 0xc9c00435, firePlanes.AsPPVoid(), false);
	return !stream.GetError();
}
#pragma code_seg()
