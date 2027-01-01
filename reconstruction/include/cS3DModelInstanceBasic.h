#ifndef SC4_CS3DMODELINSTANCEBASIC_H
#define SC4_CS3DMODELINSTANCEBASIC_H

#include "cIS3DModelInstance.h"

class cS3DModelInstanceBasic : public virtual cIS3DModelInstance
{
public:
	void d0();
	cS3DModelInstanceBasic();                        // 0x00801CF0
	virtual void vfn_own();
	virtual int16_t GetProperties();                   // 0x008018E0
	bool HasProperties(const short &mask) { return (cS3DModelInstanceBasic::GetProperties() & mask) != 0; }
	// (__forceinline and the reference parameters are known only from the bytes)
	__forceinline void AddProperties(const short &mask) { SetProperties(GetProperties() | mask); }
	__forceinline void RemoveProperties(const short &mask) { SetProperties(GetProperties() & ~mask); }
protected:
	char pad_0x08[0x14 - 0x08];
	uint32_t properties;   // +0x14, GetProperties(), SetProperties() (0x008018F0); the constructor sets it to 2. Our name.
private:
	char pad_0x18[0x2c - 0x18];
};

#endif
