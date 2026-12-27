// The particle manager singleton (DAT_00b22c30_00583860) counts its users: 0x00585110
// opens it for the first user, this function closes it after the last one.
class cSC4ServiceList_00583860_00583860
{
public:
	virtual void vfn_0x00_00583860(); virtual void vfn_0x04_00583860(); virtual void vfn_0x08_00583860();
	virtual void vfn_0x0c_00583860(); virtual void vfn_0x10_00583860(); virtual void vfn_0x14_00583860();
	virtual void Remove(void *service, unsigned int priority);   // +0x18
};
cSC4ServiceList_00583860_00583860 *GetServiceList_00602600_00583860();

class cSC4ParticleManager_00583860_00583860;

class cISC43DRender_00583860_00583860
{
public:
	virtual void vfn_0x00_00583860(); virtual void vfn_0x04_00583860(); virtual void vfn_0x08_00583860(); virtual void vfn_0x0c_00583860();
	virtual void vfn_0x10_00583860(); virtual void vfn_0x14_00583860(); virtual void vfn_0x18_00583860(); virtual void vfn_0x1c_00583860();
	virtual void vfn_0x20_00583860(); virtual void vfn_0x24_00583860(); virtual void vfn_0x28_00583860(); virtual void vfn_0x2c_00583860();
	virtual void vfn_0x30_00583860(); virtual void vfn_0x34_00583860(); virtual void vfn_0x38_00583860(); virtual void vfn_0x3c_00583860();
	virtual void vfn_0x40_00583860(); virtual void vfn_0x44_00583860(); virtual void vfn_0x48_00583860(); virtual void vfn_0x4c_00583860();
	virtual void vfn_0x50_00583860(); virtual void vfn_0x54_00583860(); virtual void vfn_0x58_00583860(); virtual void vfn_0x5c_00583860();
	virtual void vfn_0x60_00583860(); virtual void vfn_0x64_00583860(); virtual void vfn_0x68_00583860(); virtual void vfn_0x6c_00583860();
	virtual void vfn_0x70_00583860(); virtual void vfn_0x74_00583860(); virtual void vfn_0x78_00583860(); virtual void vfn_0x7c_00583860();
	virtual void vfn_0x80_00583860();
	virtual void RemoveViewObject(cSC4ParticleManager_00583860_00583860 *manager);   // +0x84
};
extern cISC43DRender_00583860_00583860 *DAT_00b43dd0_00583860;

class cSC4ParticleManager_00583860_00583860
{
public:
	virtual void vfn_0x00_00583860(); virtual void AddRef(); virtual void Release();
	void Close();
private:
	char pad_0x04[0x0c - 0x04];
	char service[0x30 - 0x0c];   // +0x0C, the second interface
	int userCount;               // +0x30
};
extern cSC4ParticleManager_00583860_00583860 *DAT_00b22c30_00583860;

inline void cSC4ParticleManager_00583860_00583860::Close()
{
	if (--userCount == 0)
	{
		cSC4ServiceList_00583860_00583860 *services = GetServiceList_00602600_00583860();
		if (services)
			services->Remove(service, 0xc0);
		if (DAT_00b43dd0_00583860)
			DAT_00b43dd0_00583860->RemoveViewObject(this);
		DAT_00b22c30_00583860->Release();
		DAT_00b22c30_00583860 = 0;
	}
}

#pragma code_seg(".text$00583860")
void CloseParticleManager_00583860_00583860()
{
	DAT_00b22c30_00583860->Close();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
