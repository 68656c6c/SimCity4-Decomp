#include <math.h>
#include <hash_map>
#include "SC4DrawContext.h"
#include "cISC43DRender.h"
#include "cISC4LightingManager.h"
#include "cSC4PowerPoleOccupant.h"
#pragma intrinsic(sqrt)

struct cS3DVector4 { float x, y, z, w; };
inline cS3DVector3 Modulate(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.x * b.x, a.y * b.y, a.z * b.z); }
class cS3DTextureBinding
{
public:
	int *texture;   // +0x00, the number the driver has for the texture stands first
};
typedef std::hash_map<unsigned long, cS3DTextureBinding *> tTextureMap;
extern tTextureMap DAT_00b46784;                     // sTexResIdToInfoMap in the Mac builds, the textures by their instance
extern int DAT_00b0c0a8_0064C800;                    // sCurZoom, the zoom the textures are loaded for
extern cS3DVector3 DAT_00b0c0b0_0064C800;            // the color without a highlight
extern float DAT_00b0c0ac_0064C800;                  // 1.0f, numerator of the normalisation
extern float DAT_00b46778_0064C800;                  // the coordinate a new vector starts with
extern cSC4PackedRenderState DAT_00b4677c;           // sPackedRenderState
extern cISC43DRender *DAT_00b43dd0_0064C800;
void GetNormalToTriangle(const cS3DVector3 *a, const cS3DVector3 *b, const cS3DVector3 *c, cS3DVector3 *normal);   // 0x005D6EA0
inline void SetCorner(cS3DVector3 &corner, const sVF_V3F_C4UB_T2F &vertex)
{
	corner.x = vertex.x;
	corner.y = vertex.y;
	corner.z = vertex.z;
}
inline void Normalize(cS3DVector3 &v)
{
	float s = DAT_00b0c0ac_0064C800 / (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x);
	v.x *= s;
	v.y *= s;
	v.z *= s;
}

#pragma code_seg(".text$0064C800")
int32_t cSC4PowerPoleOccupant::Draw(SC4DrawContext *context, bool highlighted)
{
	if (!model)
	{
		LoadModel();
		CreateFloor();
		CreateWalls();
	}
	cS3DVector3 color;
	if (highlighted)
	{
		const cS3DVector4 &highlightColor = context->highlightColors[drawAttributes.highlight];
		color = reinterpret_cast<const cS3DVector3 &>(highlightColor);
	}
	else
	{
		color = DAT_00b0c0b0_0064C800;
	}
	if (DAT_00b0c0a8_0064C800 != context->zoom || zoom != context->zoom || rotation != context->rotation)
	{
		ChangeZoomLevel(context);
	}
	cIS3DModelInstance *poleModel = model;
	if (poleModel)
	{
		poleModel->SetDrawAttributes(drawAttributes);
		model->Draw(context, false);
	}
	context->SetRenderState(DAT_00b4677c);
	context->ResetModelViewTransform();
	cS3DVector3 normal(DAT_00b46778_0064C800, DAT_00b46778_0064C800, DAT_00b46778_0064C800);
	cS3DVector3 tri[3];
	sVF_V3F_C4UB_T2F *floorCorners = floorVertices.begin();
	SetCorner(tri[0], floorCorners[0]);
	SetCorner(tri[1], floorCorners[1]);
	SetCorner(tri[2], floorCorners[2]);
	GetNormalToTriangle(&tri[0], &tri[1], &tri[2], &normal);
	Normalize(normal);
	cISC4LightingManager *lightingManager = DAT_00b43dd0_0064C800->GetLightingManager();
	cS3DVector3 light = lightingManager->GetColor(normal, tri[0]);
	context->SetShade(reinterpret_cast<const cColor4 *>(&static_cast<const cS3DVector3 &>(Modulate(color, light))));
	tTextureMap::iterator texture = DAT_00b46784.find(0x912220e);
	context->SetTexFiltering(1, 1, 0);
	context->SetTexWrapModes(2, 2, 0);
	context->SetTexture(*texture->second->texture, 0);
	context->DrawPrims(6, 10, floorVertices.size(), floorVertices.begin());
	context->ResetShade();
	texture = DAT_00b46784.find(0x8080004);
	context->SetTexFiltering(1, 1, 0);
	context->SetTexWrapModes(3, 3, 0);
	context->SetTexture(*texture->second->texture, 0);
	for (int i = 0; i < 2; ++i)
	{
		sVF_V3F_C4UB_T2F *wallVertices = walls[i].begin();
		SetCorner(tri[0], wallVertices[0]);
		SetCorner(tri[1], wallVertices[1]);
		SetCorner(tri[2], wallVertices[2]);
		GetNormalToTriangle(&tri[0], &tri[1], &tri[2], &normal);
		Normalize(normal);
		cS3DVector3 wallLight = lightingManager->GetColor(normal, tri[0]);
		context->SetShade(reinterpret_cast<const cColor4 *>(&static_cast<const cS3DVector3 &>(Modulate(wallLight, color))));
		context->DrawPrims(6, 10, walls[i].size(), walls[i].begin());
	}
	context->ResetShade();
	DrawPowerlines(context);
	return 1;
}
#pragma code_seg()
