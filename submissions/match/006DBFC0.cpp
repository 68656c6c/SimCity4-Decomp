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

class cCurve_006DBFC0
{
public:
	void Init();
	void Load(void *property);
	float Evaluate(int x);
	~cCurve_006DBFC0() { if (points) ::operator delete(points); }

private:
	char *points;
	int fields[3];
};

#pragma code_seg(".text$006DBFC0")
bool __stdcall GetCurveValue_006DBFC0(cIOccupant_006DBFC0 *occupant, float &result)
{
	int x;
	if (GetIntProperty_006DBFC0(occupant->GetProperties(), 0xc910b4cf, x))
	{
		void *property = occupant->GetProperties()->GetProperty(0x8a1e07ee);
		if (property)
		{
			cCurve_006DBFC0 curve;
			curve.Init();
			curve.Load(property);
			result = curve.Evaluate(x);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4PlumbingSimulator/PRM_006DBFC0_M.cpp
// replaces-volatile: reference out parameter in the reused parameter slot
