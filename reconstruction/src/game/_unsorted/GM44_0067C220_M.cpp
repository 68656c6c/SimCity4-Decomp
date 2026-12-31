struct G44Sub { void Set(void* p); };
struct G44J { char unknown_0x00[4]; G44Sub s; bool SetKey(void* a); };
#pragma code_seg(".text$0067C220")
bool G44J::SetKey(void* a) { s.Set(a); return true; }
#pragma code_seg()
