struct H5 { char unknown_0x00[0x7f]; unsigned char b; bool HasCapacity(); };
#pragma code_seg(".text$006C2160")
bool H5::HasCapacity() { return b >= 2 && b < 4; }
#pragma code_seg()
