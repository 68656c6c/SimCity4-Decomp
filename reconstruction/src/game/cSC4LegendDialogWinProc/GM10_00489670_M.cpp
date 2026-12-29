struct H6 { virtual void v0(); virtual void AddRef(); bool QI(unsigned id, void** pp); };
#pragma code_seg(".text$00489670")
bool H6::QI(unsigned id, void** pp) { switch (id) { case 1: case 0x68f0113a: *pp = this; AddRef(); return true; } return false; }
#pragma code_seg()
