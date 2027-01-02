#ifndef SC4_CS3DMODELINSTANCEBASIC_H
#define SC4_CS3DMODELINSTANCEBASIC_H

#include "cIS3DModelInstance.h"

class cS3DModelInstanceBasic : public virtual cIS3DModelInstance
{
public:
	void d0();
	cS3DModelInstanceBasic();                        // 0x00801CF0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00801940
	virtual uint32_t AddRef();                       // 0x00801900
	virtual uint32_t Release();                      // 0x00801910
	virtual void vfn_own();
	virtual cIGZUnknown *GetOwner();                 // 0x00801850
	virtual void SetOwner(cIGZUnknown *owner);       // 0x00801860
	virtual void *GetCustomData();                   // 0x00801890
	virtual void SetCustomData(void *data);          // 0x008018A0
	virtual void GetBounds(cS3DBoundingBox &box);    // 0x008018B0
	virtual void GetTransform(cS3DTransform &transform);         // 0x00801DC0
	virtual void SetTransform(const cS3DTransform &transform);   // 0x00648F10, does nothing
	virtual bool Pick(cSC4PickContext *context);     // 0x005DEB40, returns false
	virtual int32_t GetProperties();                 // 0x008018E0
	virtual void SetProperties(int32_t newProperties);           // 0x008018F0
	virtual SC4DrawAttributes GetDrawAttributes() const;         // 0x00801E10
	virtual void SetDrawAttributes(SC4DrawAttributes &attributes);   // 0x00801E50
	virtual cIS3DResModel *GetResModel() const;      // 0x004E13E0, returns 0
	bool HasProperties(const short &mask) { return (cS3DModelInstanceBasic::GetProperties() & mask) != 0; }
	// (__forceinline and the reference parameters are known only from the bytes)
	__forceinline void AddProperties(const short &mask) { SetProperties(GetProperties() | mask); }
	__forceinline void RemoveProperties(const short &mask) { SetProperties(GetProperties() & ~mask); }
protected:
	char pad_0x08[0x14 - 0x08];
	uint32_t properties;   // +0x14, GetProperties(), SetProperties() (0x008018F0); the constructor sets it to 2. Our name.
	SC4DrawAttributes drawAttributes;   // +0x18, 0x0064CE40 and 0x0064C800 use it. Our name.
};

#endif
