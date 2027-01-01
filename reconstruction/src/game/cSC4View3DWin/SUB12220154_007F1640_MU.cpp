#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZFile.h"
#include "cISC4App.h"
#include "cIGZBuffer.h"
#include "cIGZGimexFactory.h"
#include "cISC43DRender.h"
#include "cSC4CameraControl.h"
#include "cSC4View3DWin.h"

// cSC4View3DWin::AddBackgroundImageToRenderer (007F1640)
enum { kBackgroundUnknown, kBackground2D, kBackground3D };
class cRZDirectory_007F1640 { public: static bool DoesAnyEntryExistThatMatchesPattern(const cRZString &pattern); }; // 0x91B312
extern cISC4App *gApp_007F1640;   // 0x00B43C94
#pragma code_seg(".text$007F1640")
bool cSC4View3DWin::AddBackgroundImageToRenderer()
{
    cRZString directory;
    cRZString path;
    cRZString pattern;
    cIGZBuffer *image = 0;
    const char extensions[][6] = {".bmp", ".jpg", ".png", ".gif", ".tga", ""};
    bool added = false;
    gApp_007F1640->GetPluginDirectory(directory);
    if (backgroundKind != kBackground3D)
    {
        pattern = directory + "Background2D.*";
        if (cRZDirectory_007F1640::DoesAnyEntryExistThatMatchesPattern(pattern))
        {
        // the original tests the pointer, not the text, so the loop only ends on a loaded image
        for (const char *extension = extensions[0]; extension && !image; extension += sizeof(extensions[0]))
        {
            path.assign(directory);   // assign, and += below: trial forms (#102), 1 of 16 spellings that fit; the program does not show which
            path += "Background2D";
            path += extension;
            if (cRZFile::FileExists(path) && gimexFactory->LoadFromFile(path, &image, 8))
            {
                // the renderer needs a square image with a power of two size
                int width = image->Width();
                if (width != image->Height() || (width & (width - 1)) != 0)
                {
                    image->Release();
                    image = 0;
                }
            }
        }
        }
        if (image && backgroundKind == kBackgroundUnknown)
            backgroundKind = kBackground2D;
    }
    if (backgroundKind != kBackground2D)
    {
        int zoom = (int)(float)cameraControl->zoom;
        pattern = directory + "Background3D";
        pattern += (char)('0' + zoom);
        pattern += ".*";
        if (cRZDirectory_007F1640::DoesAnyEntryExistThatMatchesPattern(pattern))
        {
        for (const char *extension = extensions[0]; extension && !image; extension += sizeof(extensions[0]))
        {
            path.assign(directory);
            path += "Background3D";
            path.push_back('0' + zoom);
            path += extension;
            if (cRZFile::FileExists(path) && gimexFactory->LoadFromFile(path, &image, 8))
            {
                // the renderer needs a square image with a power of two size
                int width = image->Width();
                if (width != image->Height() || (width & (width - 1)) != 0)
                {
                    image->Release();
                    image = 0;
                }
            }
        }
        }
        if (image && backgroundKind == kBackgroundUnknown)
            backgroundKind = kBackground3D;
    }
    if (image)
    {
        renderer->SetBackgroundPicture(image, backgroundKind == kBackground3D);
        image->Release();
        added = true;
    }
    return added;
}
#pragma code_seg()
