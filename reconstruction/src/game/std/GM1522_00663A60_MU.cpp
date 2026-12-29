//@@block 00663A60
typedef unsigned int undefined4;
int  FUN_00663a60_00663A60(int arg1, int arg2, undefined4 arg3);

struct E663A60_00663A60 { int v[5]; };
typedef bool (__cdecl *Cmp663A60)(const E663A60_00663A60 &, const E663A60_00663A60 &);
void __cdecl PopHeapAux_00663850_00663A60(E663A60_00663A60 *first, E663A60_00663A60 *last, E663A60_00663A60 *tag, Cmp663A60 comp);
#pragma code_seg(".text$00663A60")
void FUN_00663a60_00663A60(E663A60_00663A60 *first, E663A60_00663A60 *last, Cmp663A60 comp)
{
    while (last - first > 1) {
        PopHeapAux_00663850_00663A60(first, last, (E663A60_00663A60 *)0, comp);
        --last;
    }
}
#pragma code_seg()




