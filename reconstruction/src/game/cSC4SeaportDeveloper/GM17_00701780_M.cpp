struct G17Sp { char unknown_0x00[0x68]; int off; char unknown_0x6c[8]; int w; unsigned char GetCellSeaAccess(unsigned char *base, int row); };
#pragma code_seg(".text$00701780")
unsigned char G17Sp::GetCellSeaAccess(unsigned char *base, int row)
{
    return base[w * row + off];
}
#pragma code_seg()
