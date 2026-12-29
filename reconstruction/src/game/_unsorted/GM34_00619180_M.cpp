typedef unsigned int u32;
struct SubI { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual int V9(u32); };
struct C619180 { char p[0xc]; SubI s; bool Q(); };
#pragma code_seg(".text$00619180")
bool C619180::Q() { return s.V9(0x4835c6ac) != 0; }
#pragma code_seg()
