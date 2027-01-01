#include "cIGZOStream.h"
#include "cRZRandom.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DA2E0")
cIGZOStream &operator<<(cIGZOStream &stream, const cRZRandom &random)
{
	stream.SetUint32(random.integerSeed);
	stream.SetUint32(random.doubleSeed);
	stream.SetSint32(random.hasSavedGaussianNoise);
	stream.SetFloat64(random.savedGaussianNoise);
	return stream;
}
#pragma code_seg()
