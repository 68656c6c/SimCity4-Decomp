#include <string>
#include "cRZString.h"
#include "cParseError.h"

class cEffectBase_00596F50
{
public:
	virtual void BaseMethod();

private:
	int unknown[2];
};

class cHandle_00596F50
{
public:
	virtual void HandleMethod();
};

struct tEffectId_00596F50 { int unknown; };

class cEffect_00596F50 : public tEffectId_00596F50, public virtual cEffectBase_00596F50, public virtual cHandle_00596F50
{
public:
	char pad_0x08[0x428];
	cRZString name;       // +0x430
	char pad_0x444[0x68];
	bool finished;        // +0x4ac
};

class cEffectParser_00596F50
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void Finish(cHandle_00596F50 &handle);   // +0x0c
	void EndEffect(int unused, cEffect_00596F50 *effect);
};

#pragma code_seg(".text$00596F50")
void cEffectParser_00596F50::EndEffect(int unused, cEffect_00596F50 *effect)
{
	if (effect->name == "")
	{
		throw nSCRes::cParseError("Not in effects block");
	}
	effect->finished = true;
	Finish(*effect);
}
#pragma code_seg()
