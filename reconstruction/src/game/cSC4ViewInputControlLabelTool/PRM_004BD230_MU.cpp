typedef unsigned int undefined4;
 typedef unsigned short wchar_t;
#define true 1
#define false 0
extern undefined4 DAT_00b21830_004BD230;
extern undefined4 PTR_PTR_00a86864[], PTR_thunk_FUN_005fb100_00a90528[], PTR_FUN_00a90518_004BD230[];
void __fastcall FUN_005fb320_004BD230(void *p);
#pragma code_seg(".text$004BD230")
undefined4 * __fastcall FUN_004bd230_004BD230(undefined4 *arg1)
{
    FUN_005fb320_004BD230(arg1);
    {
        undefined4 *c_103;
        arg1[10] = (undefined4)PTR_PTR_00a86864;
        *arg1 = (undefined4)PTR_thunk_FUN_005fb100_00a90528;
        {
            undefined4 * c_138 = arg1;
            c_103 = c_138;
            c_103[10] = (undefined4)PTR_FUN_00a90518_004BD230;
        }
    }
    arg1[0xb] = 0;
    arg1[0xc] = 0;
    arg1[0xd] = DAT_00b21830_004BD230;
    arg1[0xe] = DAT_00b21830_004BD230;
    undefined4 * c_87 = arg1;
    c_87[0xf] = DAT_00b21830_004BD230;
    c_87[0x10] = 1;
    {
        arg1 = c_87;
        return arg1;
    }
}
#pragma code_seg()
