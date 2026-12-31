struct G20Sp { virtual void d1_a(); virtual void d2_a();  virtual void Rel(); };
struct G20Scr { char unknown_0x00[0x10c]; G20Sp *sp; bool F0099bc31(); void F0099d2fe(); bool Shutdown(); };
#pragma code_seg(".text$007AA570")
bool G20Scr::Shutdown()
{
	if (F0099bc31()) {
		if (sp) {
			sp->Rel();
			sp = 0;
		}
		F0099d2fe();
	}
	return true;
}
#pragma code_seg()
