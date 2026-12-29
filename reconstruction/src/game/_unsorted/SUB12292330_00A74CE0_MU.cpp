// Dynamic initialisers of two name pointers at file scope (.CRT$XCU entries 00B075E0, 00B075E4). cl 13.10 folds every
// constant initialiser tried into static data, so they are written as plain functions on the extern pointers.
extern const char *gPdbsEntryName_00B49068;
extern const char *gPrfEntryName_00B4906C;
#pragma code_seg(".text$00A74CE0")
void __cdecl Init_00A74CE0()
{
    gPdbsEntryName_00B49068 = "CN_PDBS";
}
#pragma code_seg(".text$00A74CF0")
void __cdecl Init_00A74CF0()
{
    gPrfEntryName_00B4906C = "CN_PRF";
}
#pragma code_seg()
