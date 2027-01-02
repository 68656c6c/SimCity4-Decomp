typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
#define NAN(x) ((x)!=(x))
char  FUN_005dd480(int *param_1, unsigned int *param_2, unsigned int *param_3, unsigned int *param_4);
unsigned char  SC4ReadCityRegionViewThumbnails(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
uint FUN_005dbc10();
uint FUN_005dbfe0();
uint NAN;

/* mac: SC4ReadRegionalCity (mac 001638d4, calls) */



/* mac: SC4WriteRegionalCity (mac 001636e4, calls) */






/* mac: SC4CreateSavePathForCity (mac 00163c8a, fp) */















/* mac: SC4ReadCityRegionViewThumbnails (mac 001579ae, fp) */



/* mac: SC4ReadCityRegionViewThumbnails (mac 00158190, fp) */
#pragma code_seg(".text$005DDA40")
unsigned char  SC4ReadCityRegionViewThumbnails(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5)
{
  unsigned char uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = FUN_005dbfe0(param_1,0,1);
  if (iVar2 != 0) {
    uVar1 = ((uint (*)())FUN_005dd480)(iVar2,param_2,param_3,param_4,param_5);
    FUN_005dbc10(iVar2);
  }
  return uVar1;
}



/* mac: SC4WriteCityRegionViewThumbnails (mac 0015754e, calls) */



/* mac: cSC4LotBaseTextureOccupant::QueryInterface (mac 00082d54, fp) */






/* mac: cSC4CellTextureModel::QueryInterface (mac 00082e24, fp) */






/* mac: cSC4CellTextureModel::LoadTextures (mac 0008315c, fp) */



/* mac: cSC4CellTextureModel::SetupPackedRenderState (mac 00082e90, fp) */


















/* mac: cSC4CellTextureModel::UpdateTextures (mac 00083760, fp) */



/* mac: std::vector<bool,std::allocator<bool>>::push_back (mac 006228f6, calls) */






/* mac: cSC4LotBaseTextureOccupant::cSC4LotBaseTextureOccupant (mac 000842f2, fp) */















/* mac: (anonymous_namespace)::GetFrameCountInLotBaseTexture (mac 000841f6, fp) */









/* mac: cSC4LotRetainingWallModel::QueryInterface (mac 00109180, fp) */






/* mac: cSC4LotRetainingWallModel::DoZoomChange (mac 00109510, fp) */


