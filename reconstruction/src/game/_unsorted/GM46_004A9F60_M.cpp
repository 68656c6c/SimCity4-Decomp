extern const double DAT_00a80990;
struct G46T_004A9F60_Map { double *Find(int *key); };
struct G46T_004A9F60 {
  char unknown_0x00[0x180];
  G46T_004A9F60_Map m;
  void SetImported(int key, double v);
};
#pragma code_seg(".text$004A9F60")
void G46T_004A9F60::SetImported(int key, double v) {
  if (v < DAT_00a80990) v = DAT_00a80990;
  *(double *)((char *)m.Find(&key) + 0x18) = v;
}
#pragma code_seg()
