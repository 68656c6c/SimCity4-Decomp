#include "cIGZIStream.h"
#include "cSC4ModelMaker.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$0048F090")
bool cSC4ModelMaker::Read(cIGZIStream &gzIn)
{
	loadedFromSavegame = true;
	uint16_t version;
	gzIn.GetUint16(version);
	if (version != 2)
		return false;
	SC4ReadGZSerializable(gzIn, 0x681bd529, (void **)&renderer, false);
	gzIn.GetSint32(zoom);
	gzIn.GetSint32(rotation);
	gzIn.GetSint32(cityWidth);
	gzIn.GetSint32(cityDepth);
	SC4Rect<int32_t> *cells = &cityCells;
	gzIn.GetSint32(cells->left);
	gzIn.GetSint32(cells->top);
	gzIn.GetSint32(cells->right);
	gzIn.GetSint32(cells->bottom);
	gzIn.GetUint32(field_0x40);
	SC4ReadGZSerializable(gzIn, 0xc6bb8334, (void **)&occupantManager, false);
	SC4ReadGZSerializable(gzIn, 0x681905bd, (void **)&lotManager, false);
	SC4ReadGZSerializable(gzIn, 0x4818e5d2, (void **)&lotDeveloper, false);
	SC4ReadGZSerializable(gzIn, 0xc70bd37e, (void **)&terrain, false);
	gzIn.GetFloat32(yaw);
	gzIn.GetFloat32(viewAngle);
	gzIn.GetFloat32(pitch);
	gzIn.GetFloat32(projectedPitch);
	gzIn.GetSint32(oldZoom);
	gzIn.GetSint32(oldRotation);
	gzIn.GetSint32(newZoom);
	gzIn.GetSint32(newRotation);
	return !gzIn.GetError();
}
#pragma code_seg()
