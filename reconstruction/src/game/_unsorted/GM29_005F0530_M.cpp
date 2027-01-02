struct G29P { void Upd(); };
struct G29E { char unknown_0x00[4]; char unknown_0x04[0x5f]; unsigned char f; void SetState(unsigned v); };
#pragma code_seg(".text$005F0530")
void G29E::SetState(unsigned v) { if (v != f) { f = (unsigned char)v; ((G29P *)((char *)this - 4))->Upd(); } }
#pragma code_seg()
