#include <map>
#include "gzcom.h"
struct G1724D_006991A0_006991A0 : cIGZUnknown {
	virtual void Init(int x) = 0; // 0x0c
};
struct G1724Dev_006991A0_006991A0 : G1724D_006991A0_006991A0 {
	G1724Dev_006991A0_006991A0(); // 0x006B7310
	char pad_0x4[0x13c - 4];
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Init(int x);
};
struct G1724Q_006991A0_006991A0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0;
    virtual int Get68() = 0; };
struct G1724G_006991A0_006991A0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual G1724Q_006991A0_006991A0 *Get1C() = 0; };
extern G1724G_006991A0_006991A0 *gG1724Sim_006991A0_006991A0; // 0x00B43D5C
void F_005FD480_006991A0(int x, int what, uint32_t *out); // 0x005FD480
typedef std::map<uint32_t, G1724D_006991A0_006991A0 *> G1724MapT_006991A0_006991A0;
struct G1724M_006991A0_006991A0 : G1724MapT_006991A0_006991A0 {
	iterator Find(const uint32_t &k); // 0x00497520
	G1724D_006991A0_006991A0 *&At(const uint32_t &k); // 0x00497A00
};
struct G1724ML_006991A0_006991A0 : std::map<long, long> {
	long &At(const long &k); // 0x00429760
};
struct G1724_006991A0_006991A0 {
	char unknown_0x00[0x5c];
	G1724M_006991A0_006991A0 devs;
	char unknown_0x68[0xb0 - 0x5c - sizeof(G1724M_006991A0_006991A0)];
	G1724ML_006991A0_006991A0 counts;
	void CreateDeveloper(int x);
};
#pragma code_seg(".text$006991A0")
void G1724_006991A0_006991A0::CreateDeveloper(int x)
{
	uint32_t id = 0;
	F_005FD480_006991A0(x, 0x21, &id);
	if (id != 0) {
		{
		G1724MapT_006991A0_006991A0::iterator it = devs.Find(id);
		if (it != devs.end()) {
			(*it).second->Init(x);
		} else {
			G1724D_006991A0_006991A0 *d = new G1724Dev_006991A0_006991A0;
			d->AddRef();
			d->Init(x);
			devs.At(id) = d;
		}
		}
		G1724G_006991A0_006991A0 *g = gG1724Sim_006991A0_006991A0;
		counts.At(id) = g->Get1C()->Get68();
	}
}
#pragma code_seg()
