#include <algorithm>
#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZBuffer.h"
#include "cIGZCOM.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"
#include "cIGZPersistResourceManager.h"
#include "cSC4WinLotConfigurationEditor.h"

class cGZPersistResourceKeyFilter_0047FC50 : public cIGZPersistResourceKeyFilter
{
public:
	cGZPersistResourceKeyFilter_0047FC50() : refCount(0) {}
	virtual ~cGZPersistResourceKeyFilter_0047FC50() {}   // 0x0047B870
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0097458B
	virtual uint32_t AddRef();
	virtual uint32_t Release();   // 0x009745B0
	virtual bool IsKeyIncluded(const cGZPersistResourceKey &key);
protected:
	uint32_t refCount;   // 0x04
};

void *GZNew_0047FC50(unsigned int size);   // 0x005E55E0

// Accepts the keys of one type and group (vtable 0x00A8D440).
class cGZPersistResourceKeyFilterByTypeAndGroup_0047FC50 : public cGZPersistResourceKeyFilter_0047FC50
{
public:
	cGZPersistResourceKeyFilterByTypeAndGroup_0047FC50(uint32_t t, uint32_t g) : type(t), group(g) {}
	static void *operator new(unsigned int size) { return GZNew_0047FC50(size); }
	virtual bool IsKeyIncluded(const cGZPersistResourceKey &key);   // 0x0047B850
protected:
	uint32_t type, group;   // 0x08, 0x0c
};

extern cIGZPersistResourceManager *DAT_00b43ca8_0047FC50;

cIGZCOM *RZGetFrameworkCOM_0047FC50();   // 0x0090DDF1
bool TextureResourceToGZBuffer_0047FC50(const cGZPersistResourceKey &key, cIGZBuffer *&buffer);   // 0x00604920

#pragma code_seg(".text$0047FC50")
void cSC4WinLotConfigurationEditor::GetAllLotBaseTextureTypes(std::vector<uint32_t> &textureTypes)
{
	if (baseTextureTypes.empty())
	{
		cIGZPersistResourceManager *resourceManager = DAT_00b43ca8_0047FC50;
		if (resourceManager)
		{
			cGZPersistResourceKeyFilterByTypeAndGroup_0047FC50 *filter = new cGZPersistResourceKeyFilterByTypeAndGroup_0047FC50(0x7ab50e44, 0x0986135e);
			filter->AddRef();
			cIGZPersistResourceKeyList *keys;
			resourceManager->GetAvailableResourceList(&keys, filter);
			filter->Release();
			for (int i = 0, count = keys->Size(); i < count; i++)
				baseTextureTypes.push_back(keys->GetKey(i).instance);
			if (baseTextureTypes.size() >= 2)
			{
				std::sort(baseTextureTypes.begin(), baseTextureTypes.end());
				// instances less than five apart belong to the same texture: keep the first
				for (uint32_t i = 0; i < baseTextureTypes.size() - 1; i++)
				{
					if (baseTextureTypes[i + 1] < baseTextureTypes[i] + 5)
					{
						baseTextureTypes.erase(baseTextureTypes.begin() + i + 1);
						i--;
					}
				}
			}
			for (uint32_t i = 0; i < baseTextureTypes.size(); i++)
			{
				cGZPersistResourceKey key(0x7ab50e44, 0x0986135e, baseTextureTypes[i] + 3);
				cIGZBuffer *buffer;
				if (!TextureResourceToGZBuffer_0047FC50(key, buffer))
				{
					if (RZGetFrameworkCOM_0047FC50()->GetClassObject(0xc470d325, 0x20732180, (void **)&buffer))
					{
						// no texture: a red square
						buffer->Init(32, 32, cGZBufferColorType(3, 16));
						buffer->Fill(buffer->ConvertRGBValueToNative(0xff, 0, 0), 0);
					}
				}
				baseTextureBuffers.push_back(buffer);
			}
		}
	}
	textureTypes = baseTextureTypes;
}
#pragma code_seg()
