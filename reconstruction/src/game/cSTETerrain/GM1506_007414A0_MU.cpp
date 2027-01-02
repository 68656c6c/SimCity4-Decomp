












struct Cell_7414_007414A0 { float f; char unknown_0x04[0x20]; };
struct Rect_7414_007414A0 { int x0, y0, x1, y1; };
struct Grid_7414_007414A0 { char unknown_0x00[0x38]; unsigned w, h; char pad_0x40[0x6c - 0x40]; Cell_7414_007414A0 *cells;
  float GetAltitudeCheckSum(const Rect_7414_007414A0 &r); };
#pragma code_seg(".text$007414A0")
float Grid_7414_007414A0::GetAltitudeCheckSum(const Rect_7414_007414A0 &r)
{
  if (r.x0 < w && r.y0 < h && r.x1 < w && r.y1 < h) {
    float s = 0.0f;
    for (int y = r.y0; y <= r.y1; y++)
      for (int i = y * w + r.x0, e = y * w + r.x1; i <= e; i++)
        s += cells[i].f;
    return s;
  }
  return 0.0f;
}
#pragma code_seg()












































































































































