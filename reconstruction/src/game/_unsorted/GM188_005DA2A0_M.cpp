#include "cIGZIStream.h"
#include "cRZRandom.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA2A0")
cIGZIStream &operator>>(cIGZIStream &stream, cRZRandom &random)
{
	stream.GetUint32(random.integerSeed);
	stream.GetUint32(random.doubleSeed);
	int32_t hasSavedGaussianNoise;
	stream.GetSint32(hasSavedGaussianNoise);
	random.hasSavedGaussianNoise = hasSavedGaussianNoise;
	stream.GetFloat64(random.savedGaussianNoise);
	return stream;
}
#pragma code_seg()
