class cInterfaceA_006476F0
{
public:
	virtual void MethodA();
};

class cInterfaceB_006476F0
{
public:
	virtual void MethodB();
};

class cInterfaceC_006476F0
{
public:
	virtual void MethodC();
};

class cInterfaceD_006476F0
{
public:
	virtual void MethodD();

private:
	int unknown[4];
};

class cInterfaceE_006476F0
{
public:
	virtual void MethodE();

private:
	int unknown[5];
};

class cInterfaceG_006476F0
{
public:
	virtual void MethodG();
};

class cInterfaceF_006476F0 : public virtual cInterfaceG_006476F0
{
public:
	virtual void MethodF();
};

class cOccupantBase_006476F0 : public cInterfaceA_006476F0, public cInterfaceB_006476F0, public cInterfaceC_006476F0, public cInterfaceD_006476F0,
	public cInterfaceE_006476F0, public cInterfaceF_006476F0
{
public:
	cOccupantBase_006476F0();   // 0x0061E1A0

protected:
	char pad_0x40[0xfc];
	unsigned int flags;   // +0x13c
	char pad_0x140[0x90];
};

struct tOccupantPtr_006476F0
{
	tOccupantPtr_006476F0() : object(0) {}
	void *object;
};

class cSC4NetworkTunnelOccupant_006476F0 : public cOccupantBase_006476F0
{
public:
	cSC4NetworkTunnelOccupant_006476F0();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();
	virtual void MethodF();
	virtual void MethodG();

private:
	tOccupantPtr_006476F0 otherEnd;   // +0x1d0
	int unknown1d4;
};

#pragma code_seg(".text$006476F0")
cSC4NetworkTunnelOccupant_006476F0::cSC4NetworkTunnelOccupant_006476F0()
{
	flags &= ~0x4000;
	flags |= 0x10c00000;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4NetworkTunnelOccupant/GM1241_006476F0_M.cpp
// replaces-volatile: constructor with a virtual base class
