// flags: o2
#include "cRZURL.h"

#pragma code_seg(".text$00821C60")
cRZURL::cRZURL(const cRZString &url) : mAllowRelative(true), mParsed(false), mSchemeType(kUnknown), mURL(url), mPort(0)
{
}
#pragma code_seg()
// cRZURL_00821C60::cRZURL_00821C60(const cRZString &): the entry is 0x821C60 (the ledger lists its 9-byte head and 0x821C69 as two functions).
// submitted: noratheexplora; model Claude Opus 5.6
