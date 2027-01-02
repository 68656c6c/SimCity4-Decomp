#include "cSC4AudioScapeManager.h"

// gm6: small game-code members (names inferred / Mac names where tied)
#pragma code_seg(".text$004F5270")
uint32_t cSC4AudioScapeManager::Release()
{
	if (mRefCount > 1)
		return --mRefCount;
	delete this;
	return 0;
}

struct cB6A9450 {
	int pad[5];
	int state;
	void StepA();
	void StepB();
	void DoMonthlySimulation();
};
#pragma code_seg(".text$006A9450")
void cB6A9450::DoMonthlySimulation() { StepA(); StepB(); if (state == 3) state = 0; }

struct cZoomMgr { int Get(); };
struct cC7E5780 {
	char pad[0xf0];
	cZoomMgr *mgr;
	char pad_0xf4[0x368 - 0xf4];
	int maxLevel;
	bool CanZoomIn();
};
#pragma code_seg(".text$007E5780")
bool cC7E5780::CanZoomIn() { return mgr->Get() < maxLevel; }

struct cIn46FE30 { bool QueryInterface(unsigned, void **); };
struct cD46FE30 {
	virtual void v0();
	virtual void AddRef();
	cIn46FE30 in;
	bool QueryInterface(unsigned riid, void **ppv);
};
#pragma code_seg(".text$0046FE30")
bool cD46FE30::QueryInterface(unsigned riid, void **ppv) {
	if (riid != 0x69d25c60) return in.QueryInterface(riid, ppv);
	*ppv = this; AddRef(); return true;
}
#pragma code_seg()
