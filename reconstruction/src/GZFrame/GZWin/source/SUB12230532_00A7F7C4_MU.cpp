// flags: o1
struct ListStorage_00A7F7C4_00A7F7C4 {
    char pad_0x00[8];
    void* head;
    void Clear();
};
extern ListStorage_00A7F7C4_00A7F7C4 DAT_00b17bec_00A7F7C4_00A7F7C4;
#pragma code_seg(".text$00A7F7C4")
extern "C" void FUN_00a7f7c4_00A7F7C4_00A7F7C4()
{
    DAT_00b17bec_00A7F7C4_00A7F7C4.Clear();
}
