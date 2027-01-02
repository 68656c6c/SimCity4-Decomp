#include "SC4MessageIDs.h"
struct G85M_00585A90 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual unsigned Type(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual int Data(); };
struct G85P_00585A90 { void Handle_00585520(int d); };
struct G85_00585A90 {
	char unknown_0x00[0xc];
	bool DoMessage(G85M_00585A90 *m);
};
#pragma code_seg(".text$00585A90")
bool G85_00585A90::DoMessage(G85M_00585A90 *m)
{
	if (m->Type() != kSC4MessageAnimationTick) return 0;
	((G85P_00585A90 *)((char *)this - 0xc))->Handle_00585520(m->Data());
	return 1;
}
#pragma code_seg()
