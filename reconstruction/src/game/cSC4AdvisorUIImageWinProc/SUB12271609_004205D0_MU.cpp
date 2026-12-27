// cSC4AdvisorUIImageWinProc_004205D0::LoadModels (vtable +0x2c, called by ForceMood 0x420140): loads the two head models of the
// advisor for the current mood, or drops them.
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;
// Virtual slots without a known role are named after their vtable offset.
#define SLOT_004205D0(n) virtual void vfn_0x##n();
#define SLOT4_004205D0(n) SLOT_004205D0(n##0) SLOT_004205D0(n##4) SLOT_004205D0(n##8) SLOT_004205D0(n##c)

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct cGZPersistResourceKey
{
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
	uint32_t type, group, instance;
};
class cIS3DModelInstance_004205D0 : public virtual cIGZUnknown
{
public:
	SLOT4_004205D0(0) SLOT4_004205D0(1) SLOT_004205D0(20) SLOT_004205D0(24)
	virtual void vfn_0x28(int);
	SLOT_004205D0(2c) SLOT4_004205D0(3) SLOT4_004205D0(4)
	virtual void vfn_0x50(int);
};
class cISC4ModelResource_004205D0 : public cIGZUnknown                                // interface 0x9AD0E7E3
{
public:
	SLOT_004205D0(c)
	virtual bool CreateInstance(int, cRZAutoRefCount<cIS3DModelInstance_004205D0> &instance);   // +0x10
};
class cIGZPersistResourceManager_004205D0 : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, void **resource, uint32_t, void *);   // +0x0c
};
class cISC4Advisor_004205D0
{
public:
	SLOT4_004205D0(0) SLOT4_004205D0(1) SLOT4_004205D0(2) SLOT4_004205D0(3) SLOT_004205D0(40)
	virtual uint32_t GetHeadAnimID(uint32_t id);                                    // +0x44
};
class cISC4AdvisorSystem_004205D0
{
public:
	SLOT4_004205D0(0) SLOT_004205D0(10) SLOT_004205D0(14) SLOT_004205D0(18)
	virtual cISC4Advisor_004205D0 *GetAdvisor(int advisor);                          // +0x1c
};
class cISC4City_004205D0
{
public:
	SLOT4_004205D0(0) SLOT4_004205D0(1) SLOT4_004205D0(2) SLOT4_004205D0(3) SLOT4_004205D0(4) SLOT4_004205D0(5) SLOT4_004205D0(6) SLOT4_004205D0(7) SLOT4_004205D0(8) SLOT4_004205D0(9)
	SLOT4_004205D0(a) SLOT4_004205D0(b) SLOT4_004205D0(c) SLOT4_004205D0(d) SLOT4_004205D0(e) SLOT4_004205D0(f) SLOT4_004205D0(10) SLOT4_004205D0(11) SLOT4_004205D0(12) SLOT4_004205D0(13) SLOT_004205D0(140)
	virtual cISC4AdvisorSystem_004205D0 *GetAdvisorSystem();                           // +0x144
};
extern cISC4City_004205D0 *DAT_00b43cec_004205D0;
extern cIGZPersistResourceManager_004205D0 *DAT_00b43ca8_004205D0;
extern bool DAT_00b20d50_004205D0;                                                    // high detail models
extern const uint32_t DAT_00a83a8c_004205D0[];                                        // property ids by mood
extern const uint32_t DAT_00a83a9c_004205D0[];

template <> class cRZAutoRefCount<cIS3DModelInstance_004205D0>
{
public:
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other);                  // 0x420220
	// codegen-only: compares with p itself; the form of cRZAutoRefCount.h (old pointer read first) was tested and differs;
	// the matched 0x422B40 uses the same form
	cRZAutoRefCount &operator=(cIS3DModelInstance_004205D0 *q)
	{
		if (q != p)
		{
			cIS3DModelInstance_004205D0 *old = p;
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	cIS3DModelInstance_004205D0 *operator->() const { return p; }
	operator cIS3DModelInstance_004205D0 *() const { return p; }

	cIS3DModelInstance_004205D0 *p;
};

class cSC4AdvisorUIImageWinProc_004205D0
{
public:
	void LoadModels(bool load);
	char pad_0x00[0x10];
	int mood;                                                                // +0x10
	uint32_t imageID;                                                        // +0x14
	cRZAutoRefCount<cIS3DModelInstance_004205D0> image;                               // +0x18
	uint32_t secondID;                                                       // +0x1c
	cRZAutoRefCount<cIS3DModelInstance_004205D0> secondImage;                         // +0x20
	cRZAutoRefCount<cIS3DModelInstance_004205D0> current;                             // +0x24
	char pad_0x28[0x1c];
	int advisor;                                                             // +0x44
};
#pragma code_seg(".text$004205D0")
void cSC4AdvisorUIImageWinProc_004205D0::LoadModels(bool load)
{
	if (load)
	{
		cISC4Advisor_004205D0 *properties = DAT_00b43cec_004205D0->GetAdvisorSystem()->GetAdvisor(advisor);
		if (properties)
		{
			uint32_t newImageID = properties->GetHeadAnimID(DAT_00a83a8c_004205D0[mood]);
			uint32_t newSecondID = properties->GetHeadAnimID(DAT_00a83a9c_004205D0[mood]);
			if (imageID != newImageID)
			{
				cIGZPersistResourceManager_004205D0 *resourceManager = DAT_00b43ca8_004205D0;
				imageID = newImageID;
				image = 0;
				secondID = newSecondID;
				secondImage = 0;
				// the stores of the type and group (0x4206a9 to 0x4206d3) give this order
				cGZPersistResourceKey largeKey_004205D0(0x5ad0e817, 0xbadb57f1, imageID + 0x100);
				cGZPersistResourceKey secondLargeKey_004205D0(0x5ad0e817, 0xbadb57f1, secondID + 0x100);
				cGZPersistResourceKey key(0x5ad0e817, 0xbadb57f1, imageID);
				cGZPersistResourceKey secondKey_004205D0(0x5ad0e817, 0xbadb57f1, secondID);
				cRZAutoRefCount<cISC4ModelResource_004205D0> resource;
				if (DAT_00b20d50_004205D0 && resourceManager->GetResource(largeKey_004205D0, 0x9ad0e7e3, resource.AsPPVoid(), 0, 0))
				{
					if (resource->CreateInstance(0, image))
						image->vfn_0x50(1);
				}
				else if (resourceManager->GetResource(key, 0x9ad0e7e3, resource.AsPPVoid(), 0, 0))
				{
					if (resource->CreateInstance(0, image))
						image->vfn_0x50(1);
				}
				if (DAT_00b20d50_004205D0 && resourceManager->GetResource(secondLargeKey_004205D0, 0x9ad0e7e3, resource.AsPPVoid(), 0, 0))
				{
					if (resource->CreateInstance(0, secondImage))
						secondImage->vfn_0x50(1);
				}
				else if (resourceManager->GetResource(secondKey_004205D0, 0x9ad0e7e3, resource.AsPPVoid(), 0, 0))
				{
					if (resource->CreateInstance(0, secondImage))
						secondImage->vfn_0x50(1);
				}
				current = image;
				if (current)
					current->vfn_0x28(0);
			}
		}
	}
	else
	{
		imageID = 0;
		image = 0;
		secondID = 0;
		secondImage = 0;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
