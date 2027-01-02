// flags: o1
struct ListStorage_00A7F6B5_00A7F6B5 {
    char pad_0x00[8];
    void* head;
    void Clear();
};
extern ListStorage_00A7F6B5_00A7F6B5 DAT_00b17a04_00A7F6B5_00A7F6B5;
#pragma code_seg(".text$00A7F6B5")
extern "C" void FUN_00a7f6b5_00A7F6B5_00A7F6B5()
{
    DAT_00b17a04_00A7F6B5_00A7F6B5.Clear();
}
