#include "SC4MessageIDs.h"
struct G85P_00424FE0 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void Post(void *m); };
extern G85P_00424FE0 *DAT_00b43ccc;
struct G85M_00424FE0 {
	virtual void d0(); virtual void AddRef(); virtual void Release(); virtual void d3(); virtual void d4(); virtual void SetType(unsigned t);
	char unknown_0x04[0x28];
	G85M_00424FE0();
	void *__cdecl operator new(unsigned n);
};
#pragma code_seg(".text$00424FE0")
void SendMySimsChangedMessage()
{
	G85M_00424FE0 *m = new G85M_00424FE0;
	if (m) m->AddRef();
	m->SetType(kSC4MessageMySims_MySimsChanged);
	DAT_00b43ccc->Post(m);
	m->Release();
}
#pragma code_seg()
