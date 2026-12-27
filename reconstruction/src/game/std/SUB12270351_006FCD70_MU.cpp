//@@block 006FCD70
#include <list>
#include <vector>

typedef unsigned int uint32_t;
struct cCurvePoint_006FCD70 { float x, y; };
class cSC4ResponseCurve_006FCD70
{
public:
	cSC4ResponseCurve_006FCD70();                                    // 0x007D0410
	cSC4ResponseCurve_006FCD70(const cSC4ResponseCurve_006FCD70 &other);      // 0x005F4430
	std::vector<cCurvePoint_006FCD70> mPoints;
	int field_0x0c;
};
struct OrdinanceEffect_006FCD70
{
	float radiusFactor;                 // +0x00
	cSC4ResponseCurve_006FCD70 distanceCurve;    // +0x04
	float strengthFactor;               // +0x14
	float capacityFactor;               // +0x18
	cSC4ResponseCurve_006FCD70 gradeCurve;       // +0x1c
	int field_0x2c[2];
};
typedef std::list<OrdinanceEffect_006FCD70> OrdinanceEffectList_006FCD70;
typedef std::list<cSC4ResponseCurve_006FCD70> ResponseCurveList_006FCD70;
class cISC4Occupant_006FCD70;

class cSC4ResidentialSimulator_006FCD70
{
public:
	void GetOrdinanceCurves(cISC4Occupant_006FCD70 *occupant, uint32_t id, OrdinanceEffectList_006FCD70 *effects,
		ResponseCurveList_006FCD70 *distanceCurves, ResponseCurveList_006FCD70 *gradeCurves);
};

#pragma code_seg(".text$006FCD70")
void cSC4ResidentialSimulator_006FCD70::GetOrdinanceCurves(cISC4Occupant_006FCD70 *occupant, uint32_t id, OrdinanceEffectList_006FCD70 *effects,
	ResponseCurveList_006FCD70 *distanceCurves, ResponseCurveList_006FCD70 *gradeCurves)
{
	OrdinanceEffectList_006FCD70::iterator end = effects->end();
	OrdinanceEffectList_006FCD70::iterator i = effects->begin();
	distanceCurves->clear();
	gradeCurves->clear();
	for (; i != end; ++i)
	{
		distanceCurves->push_back((*i).distanceCurve);
		gradeCurves->push_back((*i).gradeCurve);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
