// flags: vc6pp
// Enter and leave the critical section of the sound library, with a count of how often it is held.
extern void __cdecl FUN_00868890_00864D10(void);
extern void __cdecl FUN_008688a0_00864D10(void);
extern volatile unsigned char DAT_00b50a7b_00864D10;   // volatile: loaded, changed and stored in separate instructions, both times
#pragma code_seg(".text$00864D10")
void __cdecl SNDSYS_entercritical_00864D10(void)
{
    FUN_00868890_00864D10();
    ++DAT_00b50a7b_00864D10;
}
#pragma code_seg(".text$00864D30")
void __cdecl SNDSYS_leavecritical_00864D30(void)
{
    --DAT_00b50a7b_00864D10;
    FUN_008688a0_00864D10();
}
#pragma code_seg()
// submitted: wave7-c; model claude-opus-5-5
