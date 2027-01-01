#include "cIGZOStream.h"
#include "cSC4ResponseCurve.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DB190")
cIGZOStream &operator<<(cIGZOStream &stream, const cSC4ResponseCurve &curve)
{
	std::vector<SC4Point<float> > points;
	curve.GetResponseCurveData(points);
	uint32_t count = points.size();
	stream.SetUint32(count);
	for (uint32_t i = 0; i < count; i++)
	{
		stream.SetFloat32(points[i].x);
		stream.SetFloat32(points[i].y);
	}
	return stream;
}
#pragma code_seg()
