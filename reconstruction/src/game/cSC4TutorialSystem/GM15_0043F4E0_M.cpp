struct G15D { void Do(unsigned a); };
struct cSC4TutorialSystem { char unknown_0x00[0x40]; G15D *d; bool OnTutorialEvent(unsigned a); };
#pragma code_seg(".text$0043F4E0")
bool cSC4TutorialSystem::OnTutorialEvent(unsigned a) { if (d) d->Do(a); return true; }
#pragma code_seg()
