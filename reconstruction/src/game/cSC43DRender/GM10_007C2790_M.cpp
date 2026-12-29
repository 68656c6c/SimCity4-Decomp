extern void* DAT_00b4e1e4;
struct H2 { bool HasBackingStore(); };
#pragma code_seg(".text$007C2790")
bool H2::HasBackingStore() { return DAT_00b4e1e4 != 0; }
#pragma code_seg()
