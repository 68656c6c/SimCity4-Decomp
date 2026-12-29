struct G5 { virtual void v0(); virtual void AddRef(); char pad_0xad[0xd4]; char iface[4]; bool QueryBase(unsigned id, void** pp); bool QI(unsigned id, void** pp); };
#pragma code_seg(".text$00687910")
bool G5::QI(unsigned id, void** pp) { if (id == 0x6c5ff7b) { AddRef(); *pp = iface; return true; } return QueryBase(id, pp); }
#pragma code_seg()
