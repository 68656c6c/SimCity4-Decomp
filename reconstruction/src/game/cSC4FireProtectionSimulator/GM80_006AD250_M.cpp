#include "cIGZOStream.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AD250")
bool cSC4FireProtectionSimulator::Write(cIGZOStream &stream)
{
	stream.SetUint16(3);
	cSC4ProtectionSimulator::Write(stream);
	SC4WriteGZSerializable(stream, static_cast<cIGZSerializable *>(firePlanes.p));
	return !stream.GetError();
}
#pragma code_seg()
