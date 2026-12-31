// Helpers of cS3DResModelFactory::SerialRead (0x00806FA0): the constructor of the material description, the copy constructor
// of the vector of registration points and the loop that copies shared material references. SerialRead itself is a draft
// (dec/stl102_00806FA0_nm.cpp): it is not exact since the STL set-up of #102.
#include <algorithm>
#include <vector>
#include "cRZString.h"

class cS3DTextureBinding_00806FA0
{
public:
	uint32_t Release();      // 0x008090E0
};

struct sTextureSlot_00806FA0   // 0x14 bytes
{
	uint32_t instance;
	cS3DTextureBinding_00806FA0 *binding;
	uint32_t wrapU;
	uint32_t wrapV;
	uint32_t filter;
	~sTextureSlot_00806FA0()
	{
		if (binding)
			binding->Release();
	}
};

struct cS3DMaterial_00806FA0   // 0x34 bytes
{
	uint16_t flags;
	uint16_t refCount;
	uint32_t state[2];
	sTextureSlot_00806FA0 slots[2];   // +0x0c

	void AddRef() { ++refCount; }
	uint32_t Release()
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

template <class T> class tSharedRef_00806FA0
{
public:
	tSharedRef_00806FA0() : object(0) {}
	tSharedRef_00806FA0(const tSharedRef_00806FA0 &other) : object(other.object)
	{
		if (object)
			object->AddRef();
	}
	~tSharedRef_00806FA0()
	{
		if (object)
			object->Release();
	}
	tSharedRef_00806FA0 &operator=(const tSharedRef_00806FA0 &other)
	{
		if (&other != this)
			*this = other.object;
		return *this;
	}
	tSharedRef_00806FA0 &operator=(T *newObject)
	{
		T *oldObject = object;
		if (newObject != oldObject)
		{
			if (newObject)
				newObject->AddRef();
			object = newObject;
			if (oldObject)
				oldObject->Release();
		}
		return *this;
	}
	void Reset()
	{
		if (object)
		{
			T *oldObject = object;
			object = 0;
			oldObject->Release();
		}
	}
	T **Receive()
	{
		Reset();
		return &object;
	}

private:
	T *object;
};

struct sRegistrationPoint_00806FA0   // 0x1c bytes
{
	float translation[3];
	float orientation[4];
};

struct sTextureDescription_00806FA0   // 0x20 bytes
{
	uint32_t instance;
	cRZString name;        // +0x04
	uint16_t animRate;     // +0x18
	uint16_t animMode;
	uint8_t wrapU;         // +0x1c
	uint8_t wrapV;
	uint8_t magFilter;
	uint8_t minFilter;
};

struct sMaterialDescription_00806FA0   // 0x54 bytes
{
	uint32_t flags;
	uint8_t alphaFunc;
	uint8_t depthFunc;
	uint8_t sourceBlend;
	uint8_t destBlend;
	uint16_t alphaThreshold;
	uint32_t materialClass;            // +0x0c
	uint32_t textureCount;             // +0x10
	sTextureDescription_00806FA0 textures[2];   // +0x14
	sMaterialDescription_00806FA0();            // 0x00804B70
};

#pragma code_seg(".text$00804B70")
sMaterialDescription_00806FA0::sMaterialDescription_00806FA0()
{
}
#pragma code_seg()

template class std::vector<sRegistrationPoint_00806FA0>;
typedef tSharedRef_00806FA0<cS3DMaterial_00806FA0> tMaterialRef_00806FA0;
template tMaterialRef_00806FA0 *_STL::__copy(tMaterialRef_00806FA0 *, tMaterialRef_00806FA0 *, tMaterialRef_00806FA0 *, const std::random_access_iterator_tag &, int *);
// @place 00804600 ??0?$vector@UsRegistrationPoint_00806FA0@@V?$allocator@UsRegistrationPoint_00806FA0@@@_STL@@@_STL@@QAE@ABV01@@Z
// @place 008048D0 ??$__copy@PAV?$tSharedRef_00806FA0@UcS3DMaterial_00806FA0@@@@PAV1@H@_STL@@YAPAV?$tSharedRef_00806FA0@UcS3DMaterial_00806FA0@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
