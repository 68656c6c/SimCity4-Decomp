//@@block 00505540

struct C_505540_00505540 { char pad_0xad[0x58]; int v[3];
  bool Get(int *out); };
#pragma code_seg(".text$00505540")
bool C_505540_00505540::Get(int *out)
{
  out[0] = v[0];
  out[1] = v[1];
  out[2] = v[2];
  return true;
}
#pragma code_seg()



