struct cRZVariant { char unknown_0x00[14]; unsigned short count; unsigned GetCount() const; };
#pragma code_seg(".text$005FD600")
unsigned cRZVariant::GetCount() const { return count; }
#pragma code_seg()
