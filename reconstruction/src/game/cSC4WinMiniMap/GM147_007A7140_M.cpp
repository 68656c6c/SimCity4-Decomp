#include "SC4MessageIDs.h"
struct G147S_007A7140 {
	virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
	virtual void Reg(void *obj, unsigned id);
};
extern G147S_007A7140 *DAT_00b43ccc;
struct G147T_007A7140 {
	char unknown_0x00[0xdc];
	int o;
	unsigned flags;
	char unknown_0xe4[0x18];
	char on;
	char unknown_0xfd[4];
	char hooked;
	void HookOccupantMessages();
};
#pragma code_seg(".text$007A7140")
void G147T_007A7140::HookOccupantMessages()
{
	if (!hooked && on) {
		G147S_007A7140 *p = DAT_00b43ccc;
		if (flags & 2) {
			p->Reg(&o, kSC4MessageInsertOccupant);
			p->Reg(&o, kSC4MessageRemoveOccupant);
		}
		hooked = 1;
	}
}
#pragma code_seg()
