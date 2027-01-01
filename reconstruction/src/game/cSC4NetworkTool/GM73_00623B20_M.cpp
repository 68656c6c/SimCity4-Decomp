#include "cSC4NetworkTool.h"

struct G73O_00623B20 { virtual void v0(); virtual void AddRef(); G73O_00623B20 *Ctor_00645D50(); void Init_00645240(void *a, int b); };
#pragma code_seg(".text$00623B20")
uint8_t cSC4NetworkTool::GetUITool(cISC4NetworkToolUI **outUi)
{
	void *m = operator new(0x134);
	G73O_00623B20 *o = m ? ((G73O_00623B20 *)m)->Ctor_00645D50() : 0;
	o->AddRef();
	o->Init_00645240(this, networkType);
	*outUi = reinterpret_cast<cISC4NetworkToolUI *>(o);
	return true;
}
#pragma code_seg()
