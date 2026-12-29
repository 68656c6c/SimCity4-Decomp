// d26 draft batch: 0x424D00-0x429760
typedef unsigned int uint32_t;
void __cdecl d26Msg_603040(void *dst, uint32_t a, uint32_t b, int c);   // 0x603040
struct d26Fl_00424D00 { int pad0[2]; int a; char pad_0xc[200 - 12]; float val; char GetHQAsText(void *dst); char F5b_424D90(); };

#pragma code_seg(".text$00424D00")
char d26Fl_00424D00::GetHQAsText(void *dst)
{
    if (a == 0)
    {
        return 0;
    }
    if (val < 50.0f)
    {
        d26Msg_603040(dst, 0xea5524eb, 0xa5fe2df, 0);
        return 1;
    }
    if (val < 100.0f)
    {
        d26Msg_603040(dst, 0x6a231eaa, 0xaa317340, 0);
        return 1;
    }
    d26Msg_603040(dst, 0xea5524eb, 0x6a5fe294, 0);
    return 1;
}
#pragma code_seg()
