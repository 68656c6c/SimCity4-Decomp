struct S5E8_005E8A60 { char unknown_0x00[0x2c]; unsigned char x, y; void SetRemovalFlags(unsigned char f); void UnsetRemovalFlags(unsigned char f); };
#pragma code_seg(".text$005E8A60")
void S5E8_005E8A60::SetRemovalFlags(unsigned char f)
{
    unsigned char ny = y, nx = x;
    if (f & 1) { ++ny; *(unsigned short *)&x = (unsigned short)((ny << 8) | nx); }
    if (f & 2) { *(unsigned short *)&x = (unsigned short)((ny << 8) | (unsigned char)(nx + 1)); }
}
#pragma code_seg()
#pragma code_seg(".text$005E8AA0")
void S5E8_005E8A60::UnsetRemovalFlags(unsigned char f)
{
    unsigned char ny = y, nx = x;
    if (f & 1) { --ny; *(unsigned short *)&x = (unsigned short)((ny << 8) | nx); }
    if (f & 2) { *(unsigned short *)&x = (unsigned short)((ny << 8) | (unsigned char)(nx - 1)); }
}
#pragma code_seg()
