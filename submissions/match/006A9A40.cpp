class cTarget_006A9A40
{
public:
	void Update();   // 0x006A9980
};

class cOwner_006A9A40
{
public:
	void SetAmount(__int64 newAmount);

private:
	char pad_0x00[0x48];
	__int64 amount;             // +0x48, never negative
	char pad_0x50[0x10];
	cTarget_006A9A40 *target;   // +0x60
};

#pragma code_seg(".text$006A9A40")
void cOwner_006A9A40::SetAmount(__int64 newAmount)
{
	amount = newAmount < 0 ? 0 : newAmount;
	target->Update();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_006A9A40_M.cpp
// replaces-volatile: clamp written as a conditional expression
