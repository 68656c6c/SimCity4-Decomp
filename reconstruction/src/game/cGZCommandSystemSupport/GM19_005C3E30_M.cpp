struct G19Z { virtual void v0(); virtual void AddRef(); bool Q1(unsigned id, void** out); bool Q2(unsigned id, void** out); };
#pragma code_seg(".text$005C3E30")
bool G19Z::Q1(unsigned id, void** out) { if (id == 0x452294aa) { *out = this; AddRef(); return true; } return false; }
#pragma code_seg()
