//@@block 00802F50
typedef unsigned int uint;
typedef unsigned int undefined4;
void __fastcall FUN_00802f50_00805D40_00805D40(int *arg1, int _edx, int *arg2, int *arg3, undefined4 arg4, uint arg5, char arg6);
int FUN_0050ba20_00805D40_00805D40(...);
int FUN_00511040_00805D40_00805D40(...);
int FUN_0090cf54_00805D40_00805D40(...);
int FUN_0090cf63_00805D40_00805D40(...);

#pragma code_seg(".text$00805D40")
struct O802_00805D40_00805D40 { short rc; };
__forceinline void cons802_00805D40_00805D40(O802_00805D40_00805D40 **p, O802_00805D40_00805D40 *const &v) { if (p) { O802_00805D40_00805D40 *e = v; *p = e; if (e) e->rc++; } }
__forceinline O802_00805D40_00805D40 **ucopy802_00805D40_00805D40(O802_00805D40_00805D40 **f, O802_00805D40_00805D40 **l, O802_00805D40_00805D40 **r) { for (; f != l; ++f, ++r) cons802_00805D40_00805D40(r, *f); return r; }
__forceinline O802_00805D40_00805D40 **ufill802_00805D40_00805D40(O802_00805D40_00805D40 **r, uint n, O802_00805D40_00805D40 **x) { for (; n > 0; --n, ++r) cons802_00805D40_00805D40(r, *x); return r; }
void __fastcall FUN_00802f50_00805D40_00805D40(int *arg1, int _edx, int *arg2, int *arg3, undefined4 arg4, uint arg5, char arg6)
{
    uint sz = (uint)((O802_00805D40_00805D40 **)arg1[1] - (O802_00805D40_00805D40 **)arg1[0]);
    const uint &m = sz < arg5 ? arg5 : sz;
    uint len = m + sz;
    O802_00805D40_00805D40 **nb = len ? (O802_00805D40_00805D40 **)FUN_0090cf54_00805D40_00805D40(len * 4) : 0;
    O802_00805D40_00805D40 **cur = ucopy802_00805D40_00805D40((O802_00805D40_00805D40 **)arg1[0], (O802_00805D40_00805D40 **)arg2, nb);
    if (arg5 == 1)
    {
        cons802_00805D40_00805D40(cur, *(O802_00805D40_00805D40 **)arg3);
        ++cur;
    }
    else
        cur = ufill802_00805D40_00805D40(cur, arg5, (O802_00805D40_00805D40 **)arg3);
    if (!arg6)
        cur = (O802_00805D40_00805D40 **)FUN_0050ba20_00805D40_00805D40(arg2, arg1[1], cur, &arg6);
    FUN_00511040_00805D40_00805D40(arg1[0], arg1[1], &arg6);
    if (arg1[0])
        FUN_0090cf63_00805D40_00805D40(arg1[0]);
    arg1[0] = (int)nb;
    arg1[1] = (int)cur;
    arg1[2] = (int)(nb + len);
}
