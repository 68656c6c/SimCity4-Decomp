//@@block 005478E0
typedef unsigned char byte;
void  FUN_00545130(int arg1, int arg2);
int __fastcall FUN_005478e0(int arg1, int _edx, byte arg2);
int FUN_00504e30(...);

#pragma code_seg(".text$005478E0")
int __fastcall FUN_005478e0(int arg1, int _edx, byte arg2)
{
    int *p = *(int **)(arg1 + 0x270);
    if (p != (int *)0x0)
    {
        (*(void (__fastcall **)(int *))(*p + 8))(p);
    }
    ((void (__fastcall *)(int))FUN_00504e30)(arg1);
    if ((arg2 & 1) != 0)
    {
        FUN_00545130(arg1,0x27c);
    }
    return arg1;
}
#pragma code_seg()




