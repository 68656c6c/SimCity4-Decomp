typedef unsigned int u32;
struct F6EACD0 { void S(u32 a, u32 b, u32 *pa, u32 *pb); };
#pragma code_seg(".text$006EACD0")
void F6EACD0::S(u32 a, u32 b, u32 *pa, u32 *pb) { *pa = a; *pb = b; }
#pragma code_seg()
