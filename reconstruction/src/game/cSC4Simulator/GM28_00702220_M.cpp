#include "SC4MessageIDs.h"
struct G28N { char unknown_0x00[0x30]; int c; char unknown_0x34[0x10]; bool f; void Notify(unsigned id, int a, int b, int d); void Resume(); };
#pragma code_seg(".text$00702220")
void G28N::Resume() { if (f) { if (--c == 0) Notify(kSC4MessageSimPauseChange, 0, 0, 0); } }
#pragma code_seg()
