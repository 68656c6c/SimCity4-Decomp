#include "cSTETerrain.h"
struct G170X_Node_0074F0E0 { char unknown_0x00[0x14]; char data; };
struct G170X_Map_0074F0E0 { G170X_Node_0074F0E0 *head; void Find497520(G170X_Node_0074F0E0 **out, uint32_t *key); };
extern G170X_Map_0074F0E0 DAT_00b4bd58;
extern SC4Rect<int32_t> DAT_00b0d698;
#pragma code_seg(".text$0074F0E0")
bool cSTETerrain::ApplyBrush(uint32_t brush, tBrushParameters &parameters)
{
  parameters.touchedArea = DAT_00b0d698;
  G170X_Node_0074F0E0 *it;
  DAT_00b4bd58.Find497520(&it, &brush);
  if (it == DAT_00b4bd58.head) return false;
  ApplyBrushComponents(reinterpret_cast<tBrushDescription &>(it->data), parameters);
  if (parameters.redisplay && parameters.touchedArea.left <= parameters.touchedArea.right && parameters.touchedArea.top <= parameters.touchedArea.bottom)
    RedisplayTerrain(true, true, parameters.touchedArea, parameters.redisplayFlags);
  return true;
}
#pragma code_seg()
