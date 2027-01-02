#include "SC4MessageIDs.h"
struct G87_Msg_00768620 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual unsigned Type_00768620(); };
struct G87_Out_00768620 { void Upd_00767990(); };
struct G87_C_00768620 {
	char unknown_0x00[0x192]; char flag;
	bool DoMessage(G87_Msg_00768620 *m);
};
#pragma code_seg(".text$00768620")
bool G87_C_00768620::DoMessage(G87_Msg_00768620 *m)
{
	switch (m->Type_00768620()) {
	case 0x8dac3e7:
	case 0x8dac3e8:
		flag = 1;
		break;
	case kSC4MessageAnimationTick:
		if (flag) {
			flag = 0;
			((G87_Out_00768620 *)((char *)this - 0xc))->Upd_00767990();
		}
		break;
	}
	return true;
}
#pragma code_seg()
