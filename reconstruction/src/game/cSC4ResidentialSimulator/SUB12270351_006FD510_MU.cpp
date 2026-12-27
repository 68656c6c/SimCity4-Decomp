#include <list>
// TODO(layout): 0x34 bytes of an ordinance effect.
struct OrdinanceEffect_006FD510
{
	float words_0x00[5];
	float third;    // +0x14
	float second;   // +0x18
	int words_0x1c[6];
	OrdinanceEffect_006FD510(const OrdinanceEffect_006FD510 &other);
	~OrdinanceEffect_006FD510();
};
typedef std::list<OrdinanceEffect_006FD510> OrdinanceEffectList_006FD510;
struct PropertyHolder_006FD510;
class cISC4Occupant_006FD510
{
public:
	virtual bool QueryInterface(unsigned long, void **);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
	virtual void vfn_0x0c_006FD510(); virtual void vfn_0x10_006FD510(); virtual void vfn_0x14_006FD510();
	virtual PropertyHolder_006FD510 *AsPropertyHolder();
};
struct SC4Percentage_006FD510 { float v; SC4Percentage_006FD510() : v(0) {} };
struct StationInfo_006FD510 { float x; int pad_0x04[6]; SC4Percentage_006FD510 percentage; };
struct RatingInfo_006FD510 { float efficiency; StationInfo_006FD510 station; RatingInfo_006FD510() : efficiency(0) {} };
struct ResponseCurve_006FD510
{
	int words[8];
	float GetOutputValue(float x);
};
class CivicBuildingSimulator_006FD510
{
public:
	virtual void vfn_0x00_006FD510();	virtual void vfn_0x04_006FD510();	virtual void vfn_0x08_006FD510();	virtual void vfn_0x0c_006FD510();
	virtual void vfn_0x10_006FD510();	virtual void vfn_0x14_006FD510();	virtual void vfn_0x18_006FD510();	virtual void vfn_0x1c_006FD510();
	virtual void vfn_0x20_006FD510();	virtual void vfn_0x24_006FD510();	virtual void vfn_0x28_006FD510();	virtual void vfn_0x2c_006FD510();
	virtual void vfn_0x30_006FD510();	virtual void vfn_0x34_006FD510();	virtual void vfn_0x38_006FD510();	virtual void vfn_0x3c_006FD510();
	virtual void vfn_0x40_006FD510();	virtual void vfn_0x44_006FD510();	virtual void vfn_0x48_006FD510();	virtual void vfn_0x4c_006FD510();
	virtual void vfn_0x50_006FD510();	virtual void vfn_0x54_006FD510();	virtual void vfn_0x58_006FD510();	virtual void vfn_0x5c_006FD510();
	virtual void vfn_0x60_006FD510();	virtual void vfn_0x64_006FD510();	virtual void vfn_0x68_006FD510();	virtual void vfn_0x6c_006FD510();
	virtual void vfn_0x70_006FD510();	virtual void vfn_0x74_006FD510();	virtual void vfn_0x78_006FD510();	virtual void vfn_0x7c_006FD510();
	virtual void vfn_0x80_006FD510();	virtual void vfn_0x84_006FD510();	virtual void vfn_0x88_006FD510();	virtual void vfn_0x8c_006FD510();
	virtual void vfn_0x90_006FD510();	virtual void vfn_0x94_006FD510();	virtual void vfn_0x98_006FD510();	virtual void vfn_0x9c_006FD510();
	virtual void vfn_0xa0_006FD510();	virtual void vfn_0xa4_006FD510();	virtual void vfn_0xa8_006FD510();	virtual void vfn_0xac_006FD510();
	virtual void vfn_0xb0_006FD510();	virtual void vfn_0xb4_006FD510();	virtual void vfn_0xb8_006FD510();	virtual void vfn_0xbc_006FD510();
	virtual void vfn_0xc0_006FD510();	virtual void vfn_0xc4_006FD510();	virtual void vfn_0xc8_006FD510();
	virtual bool GetStationInfo(PropertyHolder_006FD510 *holder, unsigned long id, StationInfo_006FD510 *info);   // +0xCC
};
bool GetPropertyValue_006FD510(PropertyHolder_006FD510 *holder, unsigned long id, unsigned long &value);   // 0x5FD480
extern float gDefaultCapacityScale_006FD510;   // 0xB0D440
class cSC4ResidentialSimulator_006FD510
{
public:
	virtual void vfn_0x00_006FD510();	virtual void vfn_0x04_006FD510();	virtual void vfn_0x08_006FD510();	virtual void vfn_0x0c_006FD510();
	virtual void vfn_0x10_006FD510();	virtual void vfn_0x14_006FD510();	virtual void vfn_0x18_006FD510();	virtual void vfn_0x1c_006FD510();
	virtual void vfn_0x20_006FD510();	virtual void vfn_0x24_006FD510();	virtual void vfn_0x28_006FD510();	virtual void vfn_0x2c_006FD510();
	virtual void vfn_0x30_006FD510();	virtual void vfn_0x34_006FD510();	virtual void vfn_0x38_006FD510();	virtual void vfn_0x3c_006FD510();
	virtual void vfn_0x40_006FD510();	virtual void vfn_0x44_006FD510();	virtual void vfn_0x48_006FD510();	virtual void vfn_0x4c_006FD510();
	virtual void GetOccupantFundingPercentages_006FD510(cISC4Occupant_006FD510 *occupant, float *percentage, RatingInfo_006FD510 *info, bool isSchool);   // +0x50
	void EstimateCurrentOccupantCapacity(cISC4Occupant_006FD510 *occupant, unsigned long &capacity, unsigned long &units);
	bool IsBuildingOnStrike_006FD510(cISC4Occupant_006FD510 *occupant);
	// codegen-only: noinline copy of 0x6F8710 (body of the integrated SUB12131230_006F8710_MU.cpp, not byte-verified here), visible so cl knows
	// that the addresses of the caller's floats do not escape
	__declspec(noinline) void GetOccupantEfficiencyRatings_006FD510(cISC4Occupant_006FD510 *occupant, float *efficiency, float *other, bool isSchool, bool ignoreStrike)
	{
		*efficiency = gDefaultCapacityScale_006FD510;
		*other = gDefaultCapacityScale_006FD510;
		float percentage = 0.0f;
		RatingInfo_006FD510 info;
		GetOccupantFundingPercentages_006FD510(occupant, &percentage, &info, isSchool);
		if (isSchool)
		{
			if (!civicBuildings->GetStationInfo(occupant->AsPropertyHolder(), 0xea5654b6, &info.station))
				return;
			if (!ignoreStrike && IsBuildingOnStrike_006FD510(occupant))
				*efficiency = percentage * strikeScale_0x13c;
			else
				*efficiency = curve_0x148.GetOutputValue(percentage * 100.0f) * 0.01f;
			*other = curve_0x168.GetOutputValue(info.efficiency * 100.0f) * 0.01f;
			return;
		}
		if (civicBuildings->GetStationInfo(occupant->AsPropertyHolder(), 0xca565486, &info.station))
		{
			if (!ignoreStrike && IsBuildingOnStrike_006FD510(occupant))
				*efficiency = percentage * strikeScale_0xdc;
			else
				*efficiency = curve_0xe8.GetOutputValue(percentage * 100.0f) * 0.01f;
			*other = curve_0x108.GetOutputValue(info.efficiency * 100.0f) * 0.01f;
		}
	}
	bool DoesOrdinanceAffectOccupant_006FD510(cISC4Occupant_006FD510 *occupant, const OrdinanceEffect_006FD510 *effect, int id);
	// codegen-only: noinline copy of 0x6FD070 (body of the integrated GM1751_006FD070_MU.cpp, not byte-verified here), visible so cl knows that
	// the caller's list does not escape
	__declspec(noinline) void GetOrdinanceEffectListForOccupant_006FD510(cISC4Occupant_006FD510 *occupant, int id, OrdinanceEffectList_006FD510 *source, OrdinanceEffectList_006FD510 *out)
	{
		out->clear();
		OrdinanceEffectList_006FD510::iterator end = source->end();
		for (OrdinanceEffectList_006FD510::iterator i = source->begin(); i != end; ++i)
		{
			if (DoesOrdinanceAffectOccupant_006FD510(occupant, &*i, id))
				out->push_back(*i);
		}
	}
	// codegen-only: noinline copy of 0x6F9340 (written from its asm, not byte-verified), visible for the same reason; plain declarations of the three tested one by one: 0.081, 0.509, 0.509
	__declspec(noinline) void GetOrdinanceScales_006FD510(cISC4Occupant_006FD510 *occupant, OrdinanceEffectList_006FD510 &effects, float &first, float &second, float &third)
	{
		first = 1.0f;
		third = 1.0f;
		second = 1.0f;
		for (OrdinanceEffectList_006FD510::iterator i = effects.begin(); i != effects.end(); ++i)
		{
			first *= (*i).words_0x00[0];
			second *= (*i).second;
			third *= (*i).third;
		}
	}
	char pad_0x004[0xcc];
	CivicBuildingSimulator_006FD510 *civicBuildings;   // +0xD0
	char pad_0x0d4[8];
	float strikeScale_0xdc;
	char pad_0x0e0[8];
	ResponseCurve_006FD510 curve_0xe8, curve_0x108;
	char pad_0x128[0x14];
	float strikeScale_0x13c;
	char pad_0x140[8];
	ResponseCurve_006FD510 curve_0x148, curve_0x168;
	char pad_0x188[0x194 - 0x188];
	OrdinanceEffectList_006FD510 effects_0x194;
	OrdinanceEffectList_006FD510 effects_0x198;
	char pad_0x19c[0x2f4 - 0x19c];
	unsigned long peoplePerUnit;   // +0x2F4
};
#pragma code_seg(".text$006FD510")
void cSC4ResidentialSimulator_006FD510::EstimateCurrentOccupantCapacity(cISC4Occupant_006FD510 *occupant, unsigned long &capacity, unsigned long &units)
{
	float scale = gDefaultCapacityScale_006FD510;
	OrdinanceEffectList_006FD510 effects;
	float first = 1.0f, second = 1.0f, third = 1.0f;
	unsigned long value = 0;
	bool isSchool = GetPropertyValue_006FD510(occupant->AsPropertyHolder(), 0x8922041b, value);
	OrdinanceEffectList_006FD510 *source;
	int ordinance;
	unsigned long id;
	if (isSchool)
	{
		ordinance = 0xa92d8e40;
		id = 0x8922041b;
		source = &effects_0x198;
	}
	else
	{
		ordinance = 0x292d8f9b;
		id = 0x69220415;
		source = &effects_0x194;
	}
	float other;
	GetOccupantEfficiencyRatings_006FD510(occupant, &scale, &other, isSchool, true);
	effects.clear();
	GetOrdinanceEffectListForOccupant_006FD510(occupant, ordinance, source, &effects);
	if (!effects.empty())
		GetOrdinanceScales_006FD510(occupant, effects, first, second, third);
	GetPropertyValue_006FD510(occupant->AsPropertyHolder(), id, value);
	capacity = (unsigned long)((value * scale) * second);
	units = (peoplePerUnit + capacity - 1) / peoplePerUnit;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
