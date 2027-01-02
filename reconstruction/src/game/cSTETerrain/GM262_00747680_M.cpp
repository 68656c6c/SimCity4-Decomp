extern const float DAT_00a81054;
struct G262G_00747680 { char pad_u1[0x18]; float *data; };
struct G262T_00747680 {
  char unknown_0x00[0x24];
  G262G_00747680 *grid;
  char pad_0x28[0x38 - 0x28];
  unsigned w;
  unsigned h;
  bool IsLandVertex(unsigned x, unsigned y);
};
#pragma code_seg(".text$00747680")
bool G262T_00747680::IsLandVertex(unsigned x, unsigned y)
{
    if (x >= w) return false;
    if (y >= h) return false;
    float f = grid->data[(y * w + x) * 9];
    return f <= DAT_00a81054;
}
#pragma code_seg()
