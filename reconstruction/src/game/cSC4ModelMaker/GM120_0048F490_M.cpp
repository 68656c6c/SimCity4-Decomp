#include "cSC4ModelMaker.h"

// interface ID 0x097F6D98, which cSC4LotBaseTextureOccupant answers
class cBaseTexture_0048F490 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
	virtual void vfn_0x28(int32_t) = 0;
};

#pragma code_seg(".text$0048F490")
bool cSC4ModelMaker::LoadLotBaseTextureModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType)
{
	cBaseTexture_0048F490 *textures = 0;
	if (occupant->QueryInterface(0x97f6d98, (void **)&textures))
		textures->vfn_0x28(0);
	if (textures)
		textures->Release();
	return true;
}
#pragma code_seg()
