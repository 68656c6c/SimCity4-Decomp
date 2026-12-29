//@@block 005BD5A0
void __fastcall FUN_005bd5a0_005BD5A0_005838D0_005838D0(int arg1, int _edx, int arg2, int arg3);


































struct Blk_005BD5A0_005BD5A0_005838D0_005838D0
{
    unsigned char serial;
    unsigned char b1;
    unsigned char pad_0xad[2];
    int d[13];
    __forceinline Blk_005BD5A0_005BD5A0_005838D0_005838D0 &operator=(const Blk_005BD5A0_005BD5A0_005838D0_005838D0 &o)
    {
        ++serial;
        d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4];
        d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9];
        d[10] = o.d[10]; d[11] = o.d[11]; d[12] = o.d[12];
        b1 = o.b1;
        return *this;
    }
};
#pragma code_seg(".text$005838D0")
void __fastcall FUN_005bd5a0_005BD5A0_005838D0_005838D0(int arg1, int _edx, int arg2, int arg3)
{
  *(Blk_005BD5A0_005BD5A0_005838D0_005838D0 *)(arg1 + 0xc) = *(Blk_005BD5A0_005BD5A0_005838D0_005838D0 *)arg2;
  *(Blk_005BD5A0_005BD5A0_005838D0_005838D0 *)(arg1 + 0x44) = *(Blk_005BD5A0_005BD5A0_005838D0_005838D0 *)arg3;
}































































































