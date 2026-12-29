//@@block 00802F50
typedef unsigned int uint;
typedef unsigned int undefined4;
void __fastcall FUN_00802f50(int *arg1, int _edx, int *arg2, int *arg3, undefined4 arg4, uint arg5, char arg6);
int FUN_0050ba20(...);
int FUN_00511040(...);
int FUN_0090cf54(...);
int FUN_0090cf63(...);

#pragma code_seg(".text$00802F50")
struct O802 { char pad_0xad[0x2c]; short rc; };
__forceinline void cons802(O802 **p, O802 *const &v) { if (p) { O802 *e = v; *p = e; if (e) e->rc++; } }
__forceinline O802 **ucopy802(O802 **f, O802 **l, O802 **r) { for (; f != l; ++f, ++r) cons802(r, *f); return r; }
__forceinline O802 **ufill802(O802 **r, uint n, O802 **x) { for (; n > 0; --n, ++r) cons802(r, *x); return r; }
void __fastcall FUN_00802f50(int *arg1, int _edx, int *arg2, int *arg3, undefined4 arg4, uint arg5, char arg6)
{
    uint sz = (uint)((O802 **)arg1[1] - (O802 **)arg1[0]);
    const uint &m = sz < arg5 ? arg5 : sz;
    uint len = m + sz;
    O802 **nb = len ? (O802 **)FUN_0090cf54(len * 4) : 0;
    O802 **cur = ucopy802((O802 **)arg1[0], (O802 **)arg2, nb);
    if (arg5 == 1)
    {
        cons802(cur, *(O802 **)arg3);
        ++cur;
    }
    else
        cur = ufill802(cur, arg5, (O802 **)arg3);
    if (!arg6)
        cur = (O802 **)FUN_0050ba20(arg2, arg1[1], cur, &arg6);
    FUN_00511040(arg1[0], arg1[1], &arg6);
    if (arg1[0])
        FUN_0090cf63(arg1[0]);
    arg1[0] = (int)nb;
    arg1[1] = (int)cur;
    arg1[2] = (int)(nb + len);
}
#pragma code_seg()







