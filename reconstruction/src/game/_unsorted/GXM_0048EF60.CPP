#include "cIGZOStream.h"
#include "cISC43DRender.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cSC4ModelMaker.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$0048EF60")
bool cSC4ModelMaker::Write(cIGZOStream &gzOut)
{
	gzOut.SetUint16(2);
	SC4WriteGZSerializable(gzOut, renderer);
	gzOut.SetSint32(zoom);
	gzOut.SetSint32(rotation);
	gzOut.SetSint32(cityWidth);
	gzOut.SetSint32(cityDepth);
	gzOut.SetSint32(cityCells.left);
	gzOut.SetSint32(cityCells.top);
	gzOut.SetSint32(cityCells.right);
	gzOut.SetSint32(cityCells.bottom);
	gzOut.SetUint32(field_0x40);
	SC4WriteGZSerializable(gzOut, occupantManager);
	SC4WriteGZSerializable(gzOut, lotManager);
	SC4WriteGZSerializable(gzOut, lotDeveloper);
	SC4WriteGZSerializable(gzOut, terrain);
	gzOut.SetFloat32(yaw);
	gzOut.SetFloat32(viewAngle);
	gzOut.SetFloat32(pitch);
	gzOut.SetFloat32(projectedPitch);
	gzOut.SetSint32(oldZoom);
	gzOut.SetSint32(oldRotation);
	gzOut.SetSint32(newZoom);
	gzOut.SetSint32(newRotation);
	return !gzOut.GetError();
}
#pragma code_seg()
