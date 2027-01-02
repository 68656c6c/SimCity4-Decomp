struct Mem { bool Q(unsigned id, void** pp); };
struct I2 { virtual void v0(); virtual void AddRef(); char unknown_0x04[0x30]; Mem m; bool QueryInterface(unsigned id, void** pp); };
#pragma code_seg(".text$005DEB00")
bool I2::QueryInterface(unsigned id, void** pp) { if (id == 0xa9e2831d) { AddRef(); *pp = this; return true; } return m.Q(id, pp); }
#pragma code_seg()
