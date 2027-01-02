struct V32 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Cb40(); };
struct cSC4PropOccupant_005ED580 {
  V32 *vp; V32 *p;
  void F657730(int,int,int);
  int F5053E0(int,int,int,int,int,int,int);
  unsigned GetPropTimerBitfield();
  float GetAltitude(int);
  bool F7BFBD0(int,int,int,int);
  void F49DA10(int,int,int*,int*);
  void F55B7C0(int);
  void F5E56B0(int);
  void GetBoundingBox(int*,int*);
  bool F5E5E50();
};
#pragma code_seg(".text$005ED580")
unsigned cSC4PropOccupant_005ED580::GetPropTimerBitfield() { return *(unsigned char*)((char*)this + 0x60); }
#pragma code_seg()
