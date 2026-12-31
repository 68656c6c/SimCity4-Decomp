typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_005d4d60(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00aa273c;
extern unsigned char PTR_FUN_00aa2758;
uint FARPROC;
uint param_1;







#pragma code_seg(".text$005D4D60")
unsigned int * __fastcall FUN_005d4d60(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00aa2758;
  self[1] = &PTR_FUN_00aa273c;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}






/* mac: cSC4Demand::Read (mac 001746ec, fp) */



/* mac: cSC4Demand::cSC4Demand (mac 00174578, fp) */









/* mac: cSC4FoundationModel::AdjustHeightToTerrain (mac 0028aa4c, fp) */






/* mac: cSC4FoundationModel::DoZoomChange (mac 0028a446, fp) */



/* mac: cSC4FoundationOccupant::QueryInterface (mac 0010fb8a, fp) */



/* mac: cSC4FoundationOccupant::Read (mac 0010fdb8, fp) */



/* mac: cSC4FoundationOccupant::cSC4FoundationOccupant (mac 0010fd3a, fp) */












/* mac: SC4GeometryUtilities::RayIntersectsTriangle (mac 0009db6c, fp) */






/* mac: SC4GeometryUtilities::PointDistanceToRectangle (mac 0009cd6a, calls) */



/* mac: SC4GeometryUtilities::RayIntersectsPlane (mac 0009ce26, fp) */



/* mac: SC4GeometryUtilities::LinesIntersect2D (mac 0009cb16, fp) */






/* mac: SC4GeometryUtilities::LengthOfLine (mac 0009d396, calls) */



/* mac: SC4GeometryUtilities::LengthOfLine2D (mac 0009d426, calls) */



/* mac: SC4GeometryUtilities::ScaleVector2D (mac 0009d492, fp) */






/* mac: SC4GeometryUtilities::RotatePoint2D (mac 0009d5c2, fp) */



/* mac: SC4GeometryUtilities::ClipPolygonToPolygon2D (mac 0009da7e, calls) */



/* mac: cSC4GlyphTextureManager::QueryInterface (mac 004c435a, const) */




















