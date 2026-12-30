struct sRatio_006B8D50
{
	float value;

	sRatio_006B8D50() {}
	sRatio_006B8D50(float v) : value(v) {}
};

extern sRatio_006B8D50 kDefaultRatio_006B8D50;   // 0x00B0D2C0

#pragma pack(push, 4)
class cSC4LandfillDeveloper_006B8D50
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
	virtual __int64 GetCurrent();   // +0x20

	sRatio_006B8D50 GetEfficiency();

private:
	char pad_0x04[0x34];
	__int64 total;   // +0x38
};
#pragma pack(pop)

#pragma code_seg(".text$006B8D50")
sRatio_006B8D50 cSC4LandfillDeveloper_006B8D50::GetEfficiency()
{
	sRatio_006B8D50 ratio = kDefaultRatio_006B8D50;
	__int64 current = GetCurrent();
	if (total > 0)
		ratio = sRatio_006B8D50((float)((double)current / (double)total));
	return ratio;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4LandfillDeveloper/PRM_006B8D50_M.cpp
// replaces-volatile: small class returned by value
