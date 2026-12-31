#include "cIGZFramework.h"
// Misc small members around 0x98ED00 (names inferred)
typedef unsigned int u32;

cIGZFramework *RZGetFramework();
struct IImg {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual void s9() = 0; };
struct cImgSvcPtr
{
	cImgSvcPtr() : p(0)
	{
		cIGZFramework *fw = RZGetFramework();
		if (fw)
			fw->GetSystemService(0xeb2ea3cb, 0x4b2ea3b3, reinterpret_cast<void **>(&p));
	}
	~cImgSvcPtr();
	IImg *p;
};
struct cIMsg {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual u32 Type() = 0; };

struct S2 { u32 a, b; };
struct cIMetrics {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0;
    virtual void m15(S2 *out) = 0; };
class cMetricsHolder
{
public:
	S2 *Get98ED70(S2 *out);
	char pad[0xe4];
	cIMetrics *m;
};

class cTreeBase
{
public:
	struct N { u32 pad[2]; N *left; N *right; };
	void Erase98EF10(N *x);
};
void __cdecl RZSTLFree(void *);

#pragma code_seg(".text$0098ED10")
bool __stdcall Handle98ED10(cIMsg *msg)
{
	if (msg->Type() == 0x8acaa95f)
	{
		cImgSvcPtr s;
		if (s.p)
			s.p->s9();
	}
	return true;
}
#pragma code_seg(".text$0098ED70")
S2 *cMetricsHolder::Get98ED70(S2 *out)
{
	if (m)
	{
		m->m15(out);
		return out;
	}
	S2 t;
	t.b = 16;
	t.a = 1;
	*out = t;
	return out;
}
#pragma code_seg(".text$0098EF10")
void cTreeBase::Erase98EF10(N *x)
{
	while (x)
	{
		Erase98EF10(x->right);
		N *y = x->left;
		RZSTLFree(x);
		x = y;
	}
}
#pragma code_seg()
