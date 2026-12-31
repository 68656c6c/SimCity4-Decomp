// The parameter is translated in place, as in the matched neighbour 0x00610AD0.
#include <vector>
#include "gzcom.h"

struct tPathMapping_00610B40   // 16 bytes, filled by AddUKPathMapping (0x00612610); the field names are inferred
{
	uint32_t key;
	uint32_t keyMask;
	uint32_t base;
	uint32_t offsetMask;
};

class cSC4NetworkManager_00610B40 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual uint32_t MapPath(uint32_t path);   // +0x3c

private:
	unsigned char pad_0x04[0x11 - 4];
	bool mDriveOnLeft;                           // +0x11, set by Init to !GetLanguageRoadDrivingSide()
	unsigned char pad_0x12[0x5c - 0x12];
	std::vector<tPathMapping_00610B40> mPathMappings;     // +0x5c
};

#pragma code_seg(".text$00610B40")
uint32_t cSC4NetworkManager_00610B40::MapPath(uint32_t path)
{
	if (!mDriveOnLeft)
		return path;
	for (std::vector<tPathMapping_00610B40>::iterator mapping = mPathMappings.begin(); mapping != mPathMappings.end(); ++mapping)
	{
		if ((path & mapping->keyMask) == mapping->key)
		{
			path = mapping->base + (path & mapping->offsetMask);
			break;
		}
	}
	return path;
}
#pragma code_seg()
