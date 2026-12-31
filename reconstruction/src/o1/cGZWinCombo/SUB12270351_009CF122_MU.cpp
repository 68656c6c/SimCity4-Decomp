// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"

#pragma code_seg(".text$009CF122")
#pragma optimize("y", off)
bool cGZWinCombo::SetComboDownArrow(cIGZBuffer *image, const cRZRect *rect)
{
    if (arrowImage)
    {
        arrowImage->Release();
    }
    arrowImage = image;
    if (image)
    {
        image->AddRef();
    }
    int32_t arrowHeight;
    if (arrowImage)
    {
        if (rect)
        {
            int32_t left = rect->left;
            int32_t imageWidth = rect->right - left;
            imgLeft = left;
            imgTop = rect->top;
            frameW = imageWidth / 4;
            arrowHeight = rect->bottom - rect->top;
        }
        else
        {
            frameW = arrowImage->Width() / 4;
            imgLeft = 0;
            imgTop = 0;
            arrowHeight = arrowImage->Height();
        }
    }
    else
    {
        imgLeft = 0;
        imgTop = 0;
        frameW = 0x10;
        arrowHeight = GetH();
    }
    frameH = arrowHeight;
    // grow the window to the arrow's frame size where it is smaller
    int32_t width = GetW();
    int32_t height = GetH();
    int32_t newWidth = width;
    int32_t newHeight = height;
    if (width < frameW)
    {
        newWidth = frameW;
    }
    if (height < frameH)
    {
        newHeight = frameH;
    }
    SetSize(newWidth, newHeight);
    return true;
}


#pragma optimize("y", on)

#pragma code_seg()
