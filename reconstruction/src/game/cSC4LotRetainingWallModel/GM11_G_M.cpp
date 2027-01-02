struct G11Q { bool QueryInterface(unsigned, void**); };
struct G11G1 { virtual void v0(); virtual void AddRef(); char pad_0x4[0x34 - 4]; G11Q sub; bool QueryInterface(unsigned iid, void** out); };
#pragma code_seg(".text$005E1200")
bool G11G1::QueryInterface(unsigned iid, void** out) { if (iid == 0xa9e2831e) { AddRef(); *out = this; return true; } return sub.QueryInterface(iid, out); }
#pragma code_seg()
#pragma code_seg()
