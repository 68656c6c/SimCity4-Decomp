//@@block 007FB070

#pragma code_seg(".text$007FB070")
struct G1264C_007FB070 { char pad_0xad[0x84]; unsigned char flags; unsigned char val; int F(unsigned v); };
int G1264C_007FB070::F(unsigned v)
{
    bool b = v != 0;
    if (b == (bool)(flags & 1) && v == val)
        return 0;
    flags = b ? (unsigned char)(flags | 1) : (unsigned char)(flags & ~1);
    val = (unsigned char)v;
    return 2;
}
#pragma code_seg()





