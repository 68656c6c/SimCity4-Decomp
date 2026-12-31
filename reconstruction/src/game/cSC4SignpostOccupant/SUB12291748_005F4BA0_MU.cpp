#include "cISC4Occupant.h"
#include "cISC4PropOccupant.h"
#include "cIS3DModelInstance.h"
#include "cS3DModelInstanceBasic.h"
#include "cISC4SignpostOccupant.h"

class cPropInterface1_005F4BA0 { public: virtual void vfn_0x00(); };
class cSC4PropOccupant_005F4BA0 : public cISC4PropOccupant, public cPropInterface1_005F4BA0, public cISC4Occupant
{
public:
	char pad_0x0c[0x68 - 0x0c];
};
class cS3DRenderer_005F4BA0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	virtual void vfn_0x7c(cIS3DModelInstance *model, int reason);
};
extern cS3DRenderer_005F4BA0 *gRenderer_005F4BA0;                      // 0x00B43DD0

struct tColor_005F4BA0 { uint8_t red, green, blue, alpha; };
enum tSignpostColor_005F4BA0 { kSignpostColorNormal, kSignpostColorDynamic };
extern const tColor_005F4BA0 gSignpostColors_005F4BA0[2];              // 0x00AA5204, by tSignpostColor
struct tSignpostVertex_005F4BA0
{
	float x, y, z;
	uint8_t blue, green, red, alpha;
};

class cSC4SignpostOccupant_005F4BA0 : public cISC4SignpostOccupant, public cSC4PropOccupant_005F4BA0, public cS3DModelInstanceBasic
{
public:
	virtual void SetDynamic(bool on);
private:
	char pad_0x98[0xac - 0x98];
	bool mEditMode;
	char unknown_0xad[0x4c8 - 0xad];
	tSignpostVertex_005F4BA0 vertices[8];                     // +0x4c8
};

#pragma code_seg(".text$005F4BA0")
// Switches model property 1 of the signpost and gives the first four vertices the colour of the new state.
void cSC4SignpostOccupant_005F4BA0::SetDynamic(bool on)
{
	if (on == HasProperties(1))
		return;
	cS3DRenderer_005F4BA0 *renderer = gRenderer_005F4BA0;
	bool isShown = IsFlagSet(2);
	if (on)
		AddProperties(1);
	else
		RemoveProperties(1);
	int color = on ? kSignpostColorDynamic : kSignpostColorNormal;
	vertices[0].red = gSignpostColors_005F4BA0[color].red;
	vertices[0].green = gSignpostColors_005F4BA0[color].green;
	vertices[0].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[0].alpha = gSignpostColors_005F4BA0[color].alpha;
	vertices[1].red = gSignpostColors_005F4BA0[color].red;
	vertices[1].green = gSignpostColors_005F4BA0[color].green;
	vertices[1].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[1].alpha = gSignpostColors_005F4BA0[color].alpha;
	vertices[2].red = gSignpostColors_005F4BA0[color].red;
	vertices[2].green = gSignpostColors_005F4BA0[color].green;
	vertices[2].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[2].alpha = gSignpostColors_005F4BA0[color].alpha;
	vertices[3].red = gSignpostColors_005F4BA0[color].red;
	vertices[3].green = gSignpostColors_005F4BA0[color].green;
	vertices[3].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[3].alpha = gSignpostColors_005F4BA0[color].alpha;
	if (isShown)
		renderer->vfn_0x7c(this, 5);
	if (mEditMode && !on)
		SetEditMode(false);
}
#pragma code_seg()
