#ifndef SC4_CSC4RESPONSECURVE_H
#define SC4_CSC4RESPONSECURVE_H
// cSC4ResponseCurve: a function made of straight lines between points, 0x10 bytes. Method names and arguments: the Mac build (SC4ResponseCurve.cpp).
// Layout: the constructor clears four words, the copy constructor (0x005F4430) copies a vector and one more word, and 0x005F4480 fills the vector.
#include <vector>
#include "gzcom.h"
#include "SC4Point.h"

struct cGZPersistResourceKey;
class cISCProperty;

// The line that ends in a point (0x14 bytes, stride in 0x005F4760). The names are our own, from 0x005F4480, which computes the members,
// and 0x005F4250, which returns (input - startX) * slope + startY.
struct cSC4ResponseCurveSegment
{
	float x, y;             // the point
	float startX, startY;   // the point before; -FLT_MAX and the same y for the first one
	float slope;
};

class cSC4ResponseCurve
{
public:
	cSC4ResponseCurve();   // 0x007D0410
	cSC4ResponseCurve(const cSC4ResponseCurve &other);   // 0x005F4430
	cSC4ResponseCurve &operator=(const cSC4ResponseCurve &other);   // 0x005F4460

	float GetOutputValue(float input) const;   // 0x005F4250
	bool SetResponseCurveData(const std::vector<SC4Point<float> > &points);   // 0x005F4480; false without points
	bool SetResponseCurveData(const cISCProperty *property);   // 0x005F4620
	bool SetResponseCurveData(const cGZPersistResourceKey &key, uint32_t property);   // 0x005F4700
	void GetResponseCurveData(std::vector<SC4Point<float> > &points) const;   // 0x005F4760

private:
	std::vector<cSC4ResponseCurveSegment> segments;
	int segmentCount;   // +0x0C, set from segments.size() in 0x005F4480
};

#endif
