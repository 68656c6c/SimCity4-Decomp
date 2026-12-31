// cIGZUnknown without vtable stores: the original stores only the vptr of cRZString.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct cIGZMessageBox {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual int Message(const cIGZString& text, const cIGZString& title, int a, int b, int c);   // 0xb0
};
struct cIFrameCounter {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30();
    virtual int FrameCount();   // 0x34
};
class cSC4WinAnimationRecorder {
public:
    bool WriteAnimatedGraphicFile();
    void* vt;
    cIGZMessageBox* m4;
    char pad8[0x13c - 8];
    cIFrameCounter* m13c;
    char pad140[0x178 - 0x140];
    cRZString m178;
    cRZString m18c;
    int m1a0;
};

#pragma code_seg(".text$00796040")
bool cSC4WinAnimationRecorder::WriteAnimatedGraphicFile()
{
    cRZString prefix(m18c);
    cRZString directory(m178);
    cRZString path;
    // The original keeps every store of path and directory, so both were used in code that was compiled out; without a use cl
    // drops the stores. This use is a guess.
    if (false)
        path.Sprintf("%s", directory.ToChar());
    int n = m13c->FrameCount();
    m1a0 = n;
    if (n <= 0 || n > 3)
        return false;
    cRZString msg;
    msg.Sprintf("AnimationFrames written OK.\n\n Output is in %s", m178.c_str());
    m4->Message(msg, cRZString("Animation Recorder"), 0, 1, 0);
    return true;
}
#pragma code_seg()
