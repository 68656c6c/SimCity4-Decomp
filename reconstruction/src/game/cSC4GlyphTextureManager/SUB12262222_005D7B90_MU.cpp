// SC4 005D7B90: measures a string with a font, then rounds width and height (plus a 2 pixel border) up to texture sizes.
#include "cIGZFont.h"
#include "cIGZString.h"

int __cdecl G140Z_Pow2_0080A700_005D7B90(int v);

class G140Z_Mgr_005D7B90 {
public:
    void CalcStringTextureSize_005D7B90(cIGZString *str, cIGZFont *font, int *width, int *height);
};

#pragma code_seg(".text$005D7B90")
void G140Z_Mgr_005D7B90::CalcStringTextureSize_005D7B90(cIGZString *str, cIGZFont *font, int *width, int *height)
{
    int length = str->Strlen();
    int textWidth = font->GetStringWidth(str->ToChar(), length);
    int textHeight = font->CharHeight(str->ToChar(), length);
    *width = G140Z_Pow2_0080A700_005D7B90(textWidth + 2);
    *height = G140Z_Pow2_0080A700_005D7B90(textHeight + 2);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
