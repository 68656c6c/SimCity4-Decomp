struct cS3DVector3_007010E0 { float x, y, z; };

class cISCPropertyHolder_007010E0
{
public:
	virtual void vfn_0x00_007010E0();
	virtual void vfn_0x04_007010E0();
	virtual void vfn_0x08_007010E0();
	virtual bool HasProperty(int type);  // +0x0C
};

class cISC4Occupant_007010E0
{
public:
	virtual void vfn_0x00_007010E0();
	virtual void vfn_0x04_007010E0();
	virtual void vfn_0x08_007010E0();
	virtual void vfn_0x0C_007010E0();
	virtual void vfn_0x10_007010E0();
	virtual void vfn_0x14_007010E0();
	virtual cISCPropertyHolder_007010E0 *AsPropertyHolder();  // +0x18
	virtual unsigned int GetType();                // +0x1C
	virtual void GetPosition(cS3DVector3_007010E0 *position);  // +0x20
};

struct SC4RectFloat_007010E0
{
	float left, top, right, bottom;
	bool Contains(float x, float z) const { return x >= left && z >= top && x <= right && z <= bottom; }
};

extern float DAT_00b4afc0_007010E0;

class cOccupantFilterInRect_007010E0
{
public:
	bool IsOccupantIncluded(cISC4Occupant_007010E0 *occupant);

private:
	char pad_0x00[0xC];
	SC4RectFloat_007010E0 mBounds;  // +0x0C
	int mOccupantType;     // +0x1C, 0 = any
};

#pragma code_seg(".text$007010E0")
bool cOccupantFilterInRect_007010E0::IsOccupantIncluded(cISC4Occupant_007010E0 *occupant)
{
	if (occupant->GetType() != 0xa823821e)
		return false;
	cS3DVector3_007010E0 position;
	position.x = DAT_00b4afc0_007010E0;
	position.y = DAT_00b4afc0_007010E0;
	position.z = DAT_00b4afc0_007010E0;
	occupant->GetPosition(&position);
	if (!mBounds.Contains(position.x, position.z))
		return false;
	if (mOccupantType && !occupant->AsPropertyHolder()->HasProperty(mOccupantType))
		return false;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
