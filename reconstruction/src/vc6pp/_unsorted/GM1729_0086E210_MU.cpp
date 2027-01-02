// flags: vc6pp
struct H86E_0086E210 { char unknown_0x00[6]; unsigned short n; char unknown_0x08[0xc]; int offs[1]; };
#pragma code_seg(".text$0086E210")
char * __cdecl SNDBANKI_getppatch(H86E_0086E210 *p, int i) { if (i >= p->n) return 0; if (!p->offs[i]) return 0; return (char*)&p->offs[i] + p->offs[i]; }
#pragma code_seg()
