typedef unsigned short u16;
struct G97Base_00801910 { virtual void *Del(unsigned f); };
struct G97_00801910 { unsigned Rel(); };
#pragma code_seg(".text$00801910")
unsigned G97_00801910::Rel()
{
    u16 *rc = (u16*)((char*)this - 0x20);
    if (*rc > 1) { --*rc; return *rc; }
    G97Base_00801910 *b = (G97Base_00801910*)((char*)this - 0x30);
    if (b) b->Del(1);
    return 0;
}
#pragma code_seg()
