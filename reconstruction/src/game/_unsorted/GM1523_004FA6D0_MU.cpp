struct Au4F_004FA6D0 {};
struct HeliC_004FA6D0 { Au4F_004FA6D0 *FUN_0053c6e0(); };
struct BlimpC_004FA6D0 { Au4F_004FA6D0 *FUN_00523f60(); };
struct Rnd4F_004FA6D0 { unsigned FUN_009139b9(); };
struct Mgr4F_004FA6D0 { char unknown_0x00[0x50]; Rnd4F_004FA6D0 rnd; char FUN_0050f790(Au4F_004FA6D0 *); char FUN_004fa6d0_004FA6D0(Au4F_004FA6D0 *a); };
#pragma code_seg(".text$004FA6D0")
char Mgr4F_004FA6D0::FUN_004fa6d0_004FA6D0(Au4F_004FA6D0 *a)
{
    char ok = 0;
    if (a == 0) {
        if (rnd.FUN_009139b9() < 0x7fffffff) {
            void *m = operator new(0x278);
            a = m ? ((HeliC_004FA6D0 *)m)->FUN_0053c6e0() : 0;
        } else {
            void *m = operator new(0x200);
            a = m ? ((BlimpC_004FA6D0 *)m)->FUN_00523f60() : 0;
        }
    }
    if (a != 0)
        ok = FUN_0050f790(a);
    return ok;
}
#pragma code_seg()







