#include "SC4MessageIDs.h"
struct G28N { char unknown_0x00[0x30]; int c; void Notify(unsigned id, int a, int b, int d); void Pause(); };
#pragma code_seg(".text$007021E0")
void G28N::Pause() { if (++c == 1) Notify(kSC4MessageSimPauseChange, c, 0, 0); }
#pragma code_seg()
