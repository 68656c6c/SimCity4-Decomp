#ifndef SC4_CIMEMSVC_H
#define SC4_CIMEMSVC_H

struct cIMemSvc {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void* Alloc(unsigned n);   // +0x0c
	virtual void Free(void* p);
};

#endif
