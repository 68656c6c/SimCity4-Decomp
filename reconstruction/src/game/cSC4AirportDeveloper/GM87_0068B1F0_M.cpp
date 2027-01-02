#include "SC4MessageIDs.h"
struct G87_Msg_0068B1F0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual unsigned Type_0068B1F0(); };
struct G87_Out_0068B1F0 { void Act_006E9BD0(); };
struct G87_C_0068B1F0 {
	bool Base_006EA1C0(G87_Msg_0068B1F0 *m);
	bool DoMessage(G87_Msg_0068B1F0 *m);
};
#pragma code_seg(".text$0068B1F0")
bool G87_C_0068B1F0::DoMessage(G87_Msg_0068B1F0 *m)
{
	switch (m->Type_0068B1F0()) {
	case kSC4MessageGrowSmallAirport2:
	case kSC4MessageGrowLargeAirport2:
	case kSC4MessageGrowMediumAirport2:
	case kSC4MessageGrowLargeAirport1:
	case kSC4MessageGrowSmallAirport1:
	case kSC4MessageGrowMediumAirport1:
		((G87_Out_0068B1F0 *)((char *)this - 4))->Act_006E9BD0();
		return true;
	}
	return Base_006EA1C0(m);
}
#pragma code_seg()
