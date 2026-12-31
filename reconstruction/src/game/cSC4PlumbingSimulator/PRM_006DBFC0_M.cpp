#include <vector>

class cIPropertyHolder_006DBFC0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void *GetProperty(unsigned int id);   // +0x24
};

class cIOccupant_006DBFC0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual cIPropertyHolder_006DBFC0 *GetProperties();   // +0x18
};

bool GetIntProperty_006DBFC0(cIPropertyHolder_006DBFC0 *holder, unsigned int id, int &value);   // 0x005FD4F0

class cSC4ResponseCurve_006DBFC0
{
public:
	cSC4ResponseCurve_006DBFC0();   // 0x007D0410
	void SetResponseCurveData(void *property);   // 0x005F4620
	float Evaluate(int x);

private:
	std::vector<float> points;
	int field_0x0c;
};

class cSC4PlumbingSimulator_006DBFC0
{
public:
	bool GetWaterProducerConditionPercent(cIOccupant_006DBFC0 *occupant, float &result);
};

#pragma code_seg(".text$006DBFC0")
bool cSC4PlumbingSimulator_006DBFC0::GetWaterProducerConditionPercent(cIOccupant_006DBFC0 *occupant, float &result)
{
	int x;
	if (GetIntProperty_006DBFC0(occupant->GetProperties(), 0xc910b4cf, x))
	{
		void *property = occupant->GetProperties()->GetProperty(0x8a1e07ee);
		if (property)
		{
			cSC4ResponseCurve_006DBFC0 curve;
			curve.SetResponseCurveData(property);
			result = curve.Evaluate(x);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
