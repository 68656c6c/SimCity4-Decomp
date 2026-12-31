#include "cRZAutoRefCount.h"
#include "cWinV.h"
#include "gzcom.h"
#define FLD_008B1BF0(t, o) (*(t *)((char *)this + (o)))
struct cIGZFrameworkX_008B1BF0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
    virtual bool GetSystemService(uint32_t srv, uint32_t iid, void **out) = 0; };
cIGZFrameworkX_008B1BF0 *RZGetFramework();   // 0x008793EC
template <class T, uint32_t iid, uint32_t srv>
struct cSvcP_008B1BF0
{
	T *p;
	cSvcP_008B1BF0() : p(0)
	{
		cIGZFrameworkX_008B1BF0 *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP_008B1BF0();
	operator T *() const { return p; }
};
struct cIMsgReg_008B1BF0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
	virtual void Add(void *client, uint32_t id) = 0;      // 5
	virtual void Remove(void *client, uint32_t id) = 0;   // 6
};
typedef cSvcP_008B1BF0<cIMsgReg_008B1BF0, 0x652294c7, 0x4fa845b> cSvcM_008B1BF0;
struct cVec150_008B1BF0 { void Clear(); };
struct cDbgWinX_008B1BF0 : cWinV {
	bool Base99BC31_008B1BF0();
	void SetA_008B1BF0(int);
	void SetB_008B1BF0(int);
	void SetC_008B1BF0(int);
	void *Base99A804_008B1BF0();
	void *Shutdown8B1BF0();
};
#pragma code_seg(".text$008B1BF0")
void *cDbgWinX_008B1BF0::Shutdown8B1BF0() {
	if (Base99BC31_008B1BF0()) {
		SetA_008B1BF0(0);
		SetB_008B1BF0(0);
		SetC_008B1BF0(0);
		FLD_008B1BF0(cRZAutoRefCount<cIGZUnknown>, 0x12c) = 0;
		FLD_008B1BF0(cRZAutoRefCount<cIGZUnknown>, 0x134) = 0;
		FLD_008B1BF0(cRZAutoRefCount<cIGZUnknown>, 0x13c) = 0;
		FLD_008B1BF0(cVec150_008B1BF0, 0x150).Clear();
		cSvcM_008B1BF0 m;
		if (m.p) {
			m.p->Remove(this ? (char *)this + 0x128 : 0, 0xcba990d3);
			m.p->Remove(this ? (char *)this + 0x128 : 0, 0xebaaf9be);
			m.p->Remove(this ? (char *)this + 0x128 : 0, 0x8bd13ee2);
		}
	}
	return Base99A804_008B1BF0();
}
#pragma code_seg()
