typedef unsigned int u32;
struct A4B3AC0 { char p[0x18]; u32 *tab; char q[0x20-0x1c+4]; unsigned char sh; u32 GetTileInfoAtCell(int a, int b); };
#pragma code_seg(".text$004B3AC0")
u32 A4B3AC0::GetTileInfoAtCell(int a, int b) { return tab[(b << sh) + a]; }
#pragma code_seg()
