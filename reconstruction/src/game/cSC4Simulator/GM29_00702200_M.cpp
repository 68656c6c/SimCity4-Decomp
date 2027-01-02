#include "SC4MessageIDs.h"
struct G29F { char unknown_0x00[0x34]; int n; void Notify(unsigned, int, int, int); void HiddenPause(); };
#pragma code_seg(".text$00702200")
void G29F::HiddenPause() { if (++n == 1) Notify(kSC4MessageSimHiddenPauseChange, n, 0, 0); }
#pragma code_seg()
