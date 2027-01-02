struct P { char unknown_0x00[0x30]; int cfg; void A(); void B(); void ChangeLotConfiguration(int n); };
#pragma code_seg(".text$004C1360")
void P::ChangeLotConfiguration(int n) { if (cfg != n) { A(); cfg = n; B(); } }
#pragma code_seg()
