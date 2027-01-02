struct G185_00690140 { char unknown_0x00[0x28]; long long cur; long long tot; void Upd_0068FE10(); void SetTotalFunds(long long v); };
#pragma code_seg(".text$00690140")
void G185_00690140::SetTotalFunds(long long v) { if (cur != v) { cur = v; tot = v; Upd_0068FE10(); } }
#pragma code_seg()
