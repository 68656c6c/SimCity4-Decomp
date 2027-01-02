// flags: o1
#include "cHitTrackPlayer.h"
#include "cIKeyed2.h"

// ---- the keyed sound track (0x114 bytes): cHitTrackPlayer plus a second key interface at +0x104
// (the same 14-slot interface as in f188_pm28.cpp) and a three-dword key at +0x108.
// Names inferred. ctor 0x9402A1, QI 0x940312, dtor 0x940371, copy 0x9430E1, clone 0x94309C.
struct cKey3 { uint32_t a, b, c; cKey3 &operator=(const cKey3 &o) { a = o.a; b = o.b; c = o.c; return *this; } };

class cKeyedTrack : public cHitTrackPlayer, public cIKeyed2
{
public:
	cKeyedTrack(const cKey3 *k);
	~cKeyedTrack();
	cKeyedTrack &Assign(const cKeyedTrack &o);       // 0x00943112 (base part, below)
	cKeyedTrack &Copy(const cKeyedTrack &o);
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void K3(); virtual void K4(); virtual void K5(); virtual void K6();
	virtual void K7(); virtual void K8(); virtual void K9(); virtual void K10();
	virtual void K11(); virtual void K12(); virtual void K13();
	virtual bool CloneQI(uint32_t iid, void **out);
	cKey3 key;
};

#pragma code_seg(".text$009402A1")
cKeyedTrack::cKeyedTrack(const cKey3 *k)
{
	key = *k;
}
#pragma code_seg(".text$00940312")
bool cKeyedTrack::QueryInterface(uint32_t iid, void **out)
{
	switch (iid)
	{
	case 0x3b93c5e7:
		*out = static_cast<cIKeyed2 *>(this);
		AddRef();
		return true;
	case 0x456b8f1d:
		*out = static_cast<cIKeyed2 *>(this);
		AddRef();
		return true;
	}
	return cHitTrackPlayer::QueryInterface(iid, out);
}
#pragma code_seg(".text$00940371")
cKeyedTrack::~cKeyedTrack()
{
}
#pragma code_seg(".text$009430E1")
cKeyedTrack &cKeyedTrack::Copy(const cKeyedTrack &o)
{
	Assign(o);
	key = o.key;
	return *this;
}
#pragma code_seg(".text$0094309C")
bool cKeyedTrack::CloneQI(uint32_t iid, void **out)
{
	cKeyedTrack *c = new cKeyedTrack(&key);
	c->Copy(*this);
	return c->QueryInterface(iid, out);
}
#pragma code_seg()
