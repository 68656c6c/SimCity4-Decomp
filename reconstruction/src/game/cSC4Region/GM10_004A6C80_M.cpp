struct I3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 char m4; char unknown_0x05[0x5b]; void* p60; bool Init(); void A(); void B(); void C(); };
extern bool DAT_00b217b8;
#pragma code_seg(".text$004A6C80")
bool I3::Init() { if (!m4) { m4 = true; if (!DAT_00b217b8) DAT_00b217b8 = true; v7(); A(); B(); C(); } return p60 != 0; }
#pragma code_seg()
