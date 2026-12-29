struct cSC4GlyphTextureManager_005D7B70 { virtual void v0(); virtual void AddRef(); bool Q1(unsigned id, void** out); bool QueryInterface(unsigned id, void** out); };
#pragma code_seg(".text$005D7B70")
bool cSC4GlyphTextureManager_005D7B70::QueryInterface(unsigned id, void** out) { if (id == 0x0b54c519) { *out = this; AddRef(); return true; } return false; }
#pragma code_seg()
