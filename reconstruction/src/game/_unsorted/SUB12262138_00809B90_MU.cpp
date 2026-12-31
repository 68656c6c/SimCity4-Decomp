#include <hash_map>
#include "cIGZGDriver.h"

typedef unsigned int uint32_t;

struct cS3DTextureBufferInfo_00809B90
{
	uint32_t faceCount;
	uint32_t levelCount;
	uint32_t pad_0x08[3];
	uint32_t format;	// 0x14
	uint32_t pixelType;	// 0x18
	const void **levelData;	// 0x1c, levelCount pointers per face
};
struct cS3DTextureBinding_00809B90 { uint32_t *textures; };	// one texture name per face
struct cTextureEntry_00809B90
{
	char pad_0x00[0x18];
	uint32_t levelCount;	// 0x18
	uint32_t width;
	uint32_t height;
};
struct cBindingHash_00809B90 { size_t operator()(const cS3DTextureBinding_00809B90 *binding) const { return (size_t)binding >> 2; } };

class cS3DTextureBindingFactory_00809B90
{
public:
	void SetBindingImageData(cS3DTextureBinding_00809B90 *binding, const cS3DTextureBufferInfo_00809B90 *info);

	typedef std::hash_map<cS3DTextureBinding_00809B90 *, cTextureEntry_00809B90 *, cBindingHash_00809B90> tEntryMap_00809B90;
	char pad_0x00[0x28];
	tEntryMap_00809B90 mEntries;	// 0x28
	char pad_0x3c[0x78 - 0x3c];
	cIGZGDriver *mDriver;	// 0x78
};

// Loads the image data of all faces. The entry can have fewer levels than the buffer: then the largest levels are left out.
#pragma code_seg(".text$00809B90")
void cS3DTextureBindingFactory_00809B90::SetBindingImageData(cS3DTextureBinding_00809B90 *binding, const cS3DTextureBufferInfo_00809B90 *info)
{
	uint32_t format = info->format;
	uint32_t pixelType = info->pixelType;
	uint32_t faceCount = info->faceCount;
	uint32_t bufferLevels = info->levelCount;
	tEntryMap_00809B90::const_iterator it = mEntries.find(binding);
	tEntryMap_00809B90::const_iterator end = mEntries.end();
	if (it != end)
	{
		cTextureEntry_00809B90 *entry = it->second;
		uint32_t levelCount = entry->levelCount;
		uint32_t width = entry->width;
		uint32_t height = entry->height;
		const void **levelData = info->levelData;
		uint32_t firstLevel = bufferLevels - levelCount;
		uint32_t *textures = binding->textures;
		for (uint32_t face = 0; face < faceCount; ++face)
		{
			for (uint32_t level = 0; level < levelCount; ++level)
			{
				uint32_t levelWidth = width >> level;	// computed before the driver is loaded (0x809C5A), pushed twice
				mDriver->LoadTextureLevel(textures[face], level, 0, 0, levelWidth, height >> level, format, pixelType, levelWidth,
					levelData[face * bufferLevels + firstLevel + level]);
			}
		}
	}
}
#pragma code_seg()
