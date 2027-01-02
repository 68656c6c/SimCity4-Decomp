struct G142I_005807F0 {
  virtual void vfn_0x0(); virtual void vfn_0x4();
  virtual void Rel();
  virtual void vfn_0xc();
  virtual void SetX(bool b);
  virtual bool IsX();
};
struct G142_005807F0 {
  char unknown_0x00[0x30];
  G142I_005807F0* fx;
  char unknown_0x34[0x2c];
  char flag;
  void Snd(unsigned a, int b, int c, int d);
  void ShutdownTorchEffect();
};
#pragma code_seg(".text$005807F0")
void G142_005807F0::ShutdownTorchEffect() {
  if (fx) {
    if (fx->IsX()) fx->SetX(true);
    fx->Rel();
    fx = 0;
  }
  flag = 0;
  Snd(0xaa96fe8f, 0, 0, 0);
}
#pragma code_seg()
