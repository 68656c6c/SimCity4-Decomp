struct Win { bool Show(); };
struct H1 { char unknown_0x00[0x5c]; Win* w; bool ShowAdvisorWindow(); };
#pragma code_seg(".text$00418810")
bool H1::ShowAdvisorWindow() { if (w) return w->Show(); return false; }
#pragma code_seg()
