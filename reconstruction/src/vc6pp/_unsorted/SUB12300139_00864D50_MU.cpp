// flags: vc6pp
// Callback that the sound system start (0x00864D60) registers at 0x00B50AC8: runs the
// shutdown function the pointer at 0x00B107DC names (0x00864EC0).
extern void (__cdecl *DAT_00b107dc)(void);
#pragma code_seg(".text$00864D50")
void __cdecl SndSysCallShutdown_00864D50(void)
{
	DAT_00b107dc();
}
#pragma code_seg()
