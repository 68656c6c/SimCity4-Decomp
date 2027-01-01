#include "cSC4Aircraft.h"

struct iCap {
	virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
	virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
	virtual void s0A(); virtual void s0B(); virtual void s0C(); virtual void s0D(); virtual void s0E();
	virtual void s0F(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
	virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
	virtual void s19(); virtual void s1A(); virtual void s1B(); virtual void s1C();
	virtual bool Capture(int h);
};
struct cSC4ViewInputControl {
	char unknown_0x00[0x18]; int hwnd; char unknown_0x1c[4]; iCap *win;
	bool SetCapture();
};
struct cMeshData { void Free(); };     // 0x00801040
struct cS3DMeshBuilder {
	cMeshData *p; char unknown_0x04[0x34]; bool built;
	cS3DMeshBuilder *Mesh();
};

#pragma code_seg(".text$005FB130")
bool cSC4ViewInputControl::SetCapture()
{
	if (hwnd)
		return win->Capture(hwnd);
	return false;
}
#pragma code_seg(".text$00801140")
cS3DMeshBuilder *cS3DMeshBuilder::Mesh()
{
	if (built && p) {
		p->Free();
		built = false;
	}
	return this;
}
#pragma code_seg(".text$004FA850")
bool cSC4Aircraft::DoAnimationTick(uint32_t time, float elapsed)
{
	bool result = cSC4Automaton::DoAnimationTick(time, elapsed);
	GetSelfControlling();   // the program does not use the result
	return result;
}
#pragma code_seg()
