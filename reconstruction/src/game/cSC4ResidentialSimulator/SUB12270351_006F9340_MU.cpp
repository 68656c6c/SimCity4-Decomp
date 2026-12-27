//@@block 006F9340
#include <list>
#include <vector>

typedef unsigned int uint32_t;
struct cCurvePoint_006F9340 { float x, y; };
class cSC4ResponseCurve_006F9340
{
public:
	cSC4ResponseCurve_006F9340();                                    // 0x007D0410
	cSC4ResponseCurve_006F9340(const cSC4ResponseCurve_006F9340 &other);      // 0x005F4430
	std::vector<cCurvePoint_006F9340> mPoints;
	int field_0x0c;
};
struct OrdinanceEffect_006F9340
{
	float radiusFactor;                 // +0x00
	cSC4ResponseCurve_006F9340 distanceCurve;    // +0x04
	float strengthFactor;               // +0x14
	float capacityFactor;               // +0x18
	cSC4ResponseCurve_006F9340 gradeCurve;       // +0x1c
	int field_0x2c[2];
};
typedef std::list<OrdinanceEffect_006F9340> OrdinanceEffectList_006F9340;
class cISC4Occupant_006F9340;

class cSC4ResidentialSimulator_006F9340
{
public:
	void GetOrdinanceModifiers(cISC4Occupant_006F9340 *occupant, OrdinanceEffectList_006F9340 &effects, float &radius, float &capacity, float &strength);
};

#pragma code_seg(".text$006F9340")
void cSC4ResidentialSimulator_006F9340::GetOrdinanceModifiers(cISC4Occupant_006F9340 *occupant, OrdinanceEffectList_006F9340 &effects,
	float &radius, float &capacity, float &strength)
{
	OrdinanceEffectList_006F9340::iterator i = effects.begin();
	OrdinanceEffectList_006F9340::iterator end = effects.end();
	radius = 1.0f;
	strength = 1.0f;
	capacity = 1.0f;
	for (; i != end; ++i)
	{
		const OrdinanceEffect_006F9340 &effect = *i;
		radius *= effect.radiusFactor;
		capacity *= effect.capacityFactor;
		strength *= effect.strengthFactor;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
