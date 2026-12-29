//@@block 00589AF0
typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4;
undefined4 * __fastcall FUN_00589af0_00589AF0(undefined4 *arg1, int _edx, undefined4 *arg2);

struct S408a70_589_00589AF0 { void assign(undefined4, undefined4, void *); };
struct Blk_589AF0_00589AF0
{
    unsigned char serial;
    unsigned char b1;
    unsigned char pad_0xad[2];
    int d[13];
    __forceinline Blk_589AF0_00589AF0 &operator=(const Blk_589AF0_00589AF0 &o)
    {
        ++serial;
        d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4];
        d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9];
        d[10] = o.d[10]; d[11] = o.d[11]; d[12] = o.d[12];
        b1 = o.b1;
        return *this;
    }
};
#pragma code_seg(".text$00589AF0")
undefined4 * __fastcall FUN_00589af0_00589AF0(undefined4 *arg1, int _edx, undefined4 *arg2)
{
    undefined4 *pu1;
    pu1 = arg2;
    if (arg2 != arg1)
    {
        ((S408a70_589_00589AF0*)arg1)->assign(*arg2,arg2[1],&arg2);
    }
    arg1[3] = pu1[3];
    arg1[4] = pu1[4];
    *(Blk_589AF0_00589AF0 *)(arg1 + 5) = *(Blk_589AF0_00589AF0 *)(pu1 + 5);
    *(undefined1 *)(arg1 + 0x13) = *(undefined1 *)(pu1 + 0x13);
    *(undefined1 *)((int)arg1 + 0x4d) = *(undefined1 *)((int)pu1 + 0x4d);
    *(undefined2 *)((int)arg1 + 0x4e) = *(undefined2 *)((int)pu1 + 0x4e);
    *(undefined2 *)(arg1 + 0x14) = *(undefined2 *)(pu1 + 0x14);
    arg1[0x15] = pu1[0x15];
    arg1[0x16] = pu1[0x16];
    arg1[0x17] = pu1[0x17];
    arg1[0x18] = pu1[0x18];
    *(undefined2 *)(arg1 + 0x19) = *(undefined2 *)(pu1 + 0x19);
    *(undefined2 *)((int)arg1 + 0x66) = *(undefined2 *)((int)pu1 + 0x66);
    arg1[0x1a] = pu1[0x1a];
    return arg1;
}
#pragma code_seg()










