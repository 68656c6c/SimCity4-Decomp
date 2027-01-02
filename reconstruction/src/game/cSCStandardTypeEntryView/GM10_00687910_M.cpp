struct G5 { virtual void v0(); virtual void AddRef(); char unknown_0x04[0xd4]; char iface[4]; bool QueryBase(unsigned id, void** pp); bool QueryInterface(unsigned id, void** pp); };
#pragma code_seg(".text$00687910")
bool G5::QueryInterface(unsigned id, void** pp) { if (id == 0x6c5ff7b) { AddRef(); *pp = iface; return true; } return QueryBase(id, pp); }
#pragma code_seg()
