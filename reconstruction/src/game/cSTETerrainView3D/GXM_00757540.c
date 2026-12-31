typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_00756980(unsigned int *param_1);
unsigned int __fastcall FUN_00757540(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();







/* mac: cSTETerrainView3D::AssignTerrainAndWaterTextureCoordinates (mac 004edc02, calls) */






/* mac: cSTETerrainView3D::InitWaterSurfaceItems (mac 004f04b4, const) */















/* mac: cSTETerrainView3D::ComputeHeightBasedCullingInfoForDrawFrustum (mac 004efd2a, calls) */



/* mac: cSTETerrainView3D::ComputeViewFrustumOptimizationInfo (mac 004f1110, calls) */



/* mac: cSTETerrainView3D::DrawSideCliffs (mac 004f1cd0, fp) */



/* mac: cSTETerrainView3D::DrawTerrainMeshSubsetInDrawFrustum (mac 004ef6e4, fp) */



/* mac: cSTETerrainView3D::DrawTerrainMeshSubsetInViewFrustum (mac 004ef4a2, calls) */



/* mac: cSTETerrainView3D::DrawTerrainMeshSubsetWithVertBufExtensionInDrawFrustum (mac 004f39b4, fp) */



/* mac: cSTETerrainView3D::DrawTerrainMeshSubsetWithVertBufExtensionInViewFrustum (mac 004f1250, fp) */









/* mac: cSTETerrainView3D::DrawWaterBox (mac 004f1878, fp) */



/* mac: cSTETerrainView3D::DoLighting (mac 004f2d3e, calls) */






/* mac: cSTETerrainView3D::Shutdown (mac 004ef934, fp) */



/* mac: cSTETerrainView3D::UpdateLevelCellLighting (mac 004f0366, fp) */



/* mac: cSTETerrainView3D::ChangeRotation (mac 004eed6c, fp) */



/* mac: cSTETerrainView3D::cSTETerrainView3D (mac 004f67c6, fp) */






/* mac: cSTETerrainView3D::~cSTETerrainView3D (mac 004f69a2, fp) */



/* mac: cSTETerrainView3D::ObtainWaterSurfaceInfo (mac 004f2116, fp) */



/* mac: cSTETerrainView3D::ReleaseLoadedTerrainTextures (mac 004f2d76, fp) */



/* mac: cSTETerrainView3D::SetColorOfWaterSurface (mac 004f3fdc, const) */



/* mac: cSTETerrainView3D::InitializeCityEdgeLayerHeights (mac 004f2520, fp) */






/* mac: cSTETerrainView3D::ChangeTerrainType (mac 004f2dfa, calls) */



/* mac: cSTETerrainView3D::ChangeZoomLevel (mac 004f24ac, fp) */



#pragma code_seg(".text$00757540")
unsigned int __fastcall FUN_00757540(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00756980)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSTETerrainView3D::DoMessage (mac 004f22f8, fp) */



/* mac: cSTETerrainView3D::RemoveCellLevelling (mac 004f1152, fp) */



/* mac: cSTETerrainView3D::DeleteTerrainSizeSpecificDataStructures (mac 004f5934, fp) */


