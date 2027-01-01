// flags: o1
// Forwarding members around 0x9975DC (cGZWinCtrlMgr in the Mac editions): pass the call on to the wrapped object at +0xc
typedef unsigned int uint32_t;

struct Wrapped
{
	virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
	virtual void F4(uint32_t a);
	virtual uint32_t F5();
	virtual uint32_t F6(uint32_t a);
	virtual void F7(uint32_t a, uint32_t b);
};

class Forwarder
{
public:
	virtual void V0();
	void SetSystemSndVol(uint32_t a);
	uint32_t GetSystemSndVol();
	uint32_t SystemSndID(uint32_t a);
	void SetSystemSndID(uint32_t a, uint32_t b);
	char unknown_0x04[8];
	Wrapped *inner;   // +0xc
};

#pragma code_seg(".text$009975DC")
void Forwarder::SetSystemSndVol(uint32_t a)
{
	Wrapped *p = inner;
	if (p)
		p->F4(a);
}
#pragma code_seg(".text$009975EB")
uint32_t Forwarder::GetSystemSndVol()
{
	Wrapped *p = inner;
	if (p)
		return p->F5();
	return 0;
}
#pragma code_seg(".text$009975FA")
uint32_t Forwarder::SystemSndID(uint32_t a)
{
	Wrapped *p = inner;
	if (p)
		return p->F6(a);
	return 0;
}
#pragma code_seg(".text$0099760B")
void Forwarder::SetSystemSndID(uint32_t a, uint32_t b)
{
	Wrapped *p = inner;
	if (p)
		p->F7(a, b);
}
#pragma code_seg()
