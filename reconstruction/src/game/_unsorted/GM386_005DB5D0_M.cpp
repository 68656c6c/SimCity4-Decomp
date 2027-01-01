#include "cIGZIStream.h"
#include "cSC4ResponseCurve.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DB5D0")
cIGZIStream &operator>>(cIGZIStream &stream, cSC4ResponseCurve &curve)
{
	std::vector<SC4Point<float> > points;
	uint32_t count;
	stream.GetUint32(count);
	points.resize(count);
	for (uint32_t i = 0; i < count; i++)
	{
		stream.GetFloat32(points[i].x);
		stream.GetFloat32(points[i].y);
	}
	curve.SetResponseCurveData(points);
	return stream;
}
#pragma code_seg()
