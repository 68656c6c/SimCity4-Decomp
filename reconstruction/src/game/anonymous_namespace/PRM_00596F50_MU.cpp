#include <string>
#include "cRZString.h"

struct tError_00596F50 { char data[28]; };
void MakeError_00596F50(tError_00596F50 *error, const char *message);   // 0x0067A250
extern "C" __declspec(noreturn) void __stdcall ThrowException_00596F50(void *object, const void *info);   // 0x009EF84F
extern const char gErrorInfo_00596F50[];   // 0x00B024F4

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
		tError_00596F50 error;
		MakeError_00596F50(&error, "Not in effects block");
		ThrowException_00596F50(&error, gErrorInfo_00596F50);
	}
	effect->finished = true;
	Finish(*effect);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
