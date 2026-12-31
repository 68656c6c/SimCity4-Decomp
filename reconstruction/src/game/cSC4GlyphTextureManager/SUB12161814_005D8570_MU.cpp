#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <vector>
#include "cRZString.h"
unsigned RZCharLength_005D8570(const char *text, unsigned length, int encoding);
int GetSystemEncoding_005D8570();

struct cGZGlyphTexture_005D8570 {
    virtual bool QueryInterface(uint32_t riid, void **ppvObj);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
};
// ref-counting holder of a glyph texture (cRZAutoRefCount with its copy constructor)
template <class T> struct tGlyphRef_005D8570 {
    T *p;
    tGlyphRef_005D8570() : p(0) {}
    tGlyphRef_005D8570(const tGlyphRef_005D8570 &o) : p(o.p) { if (p) p->AddRef(); }
    ~tGlyphRef_005D8570() { if (p) p->Release(); }
    tGlyphRef_005D8570 &operator=(const tGlyphRef_005D8570 &o) { if (o.p != p) { if (o.p) o.p->AddRef(); T *old = p; p = o.p; if (old) old->Release(); } return *this; }
};
// a one-character cRZString temporary (its vptr and count stores are dead)
struct sCharString_005D8570 {
    virtual void QueryInterface();
    std::string text;
    int refCount;
    sCharString_005D8570(const char *p, unsigned n) : text(p, p + n), refCount(0) {}
};
struct sGlyphKey_005D8570 {
    cRZString text;
    int font;
};
struct cIGZTextSource_005D8570 {
    virtual void vfn_0x00_005D8570(); virtual void vfn_0x04_005D8570(); virtual void vfn_0x08_005D8570(); virtual void vfn_0x0c_005D8570();
    virtual void vfn_0x10_005D8570(); virtual void vfn_0x14_005D8570();
    virtual const char *Data();
    virtual int Size();
};
class GlyphTextureManager_005D8570 {
public:
    virtual void vfn_0x00_005D8570(); virtual void vfn_0x04_005D8570(); virtual void vfn_0x08_005D8570();
    virtual bool GetGlyphTexture_005D8570(sGlyphKey_005D8570 *key, tGlyphRef_005D8570<cGZGlyphTexture_005D8570> *out);
    void StringToGlyphTextureArray(sGlyphKey_005D8570 *key, cIGZTextSource_005D8570 *src, std::vector<tGlyphRef_005D8570<cGZGlyphTexture_005D8570> > *out);
};
#pragma code_seg(".text$005D8570")
void GlyphTextureManager_005D8570::StringToGlyphTextureArray(sGlyphKey_005D8570 *key, cIGZTextSource_005D8570 *src, std::vector<tGlyphRef_005D8570<cGZGlyphTexture_005D8570> > *out)
{
    out->erase(out->begin(), out->end());
    int encoding = GetSystemEncoding_005D8570();
    int left = src->Size();
    int offset = 0;
    sGlyphKey_005D8570 charKey_005D8570(*key);
    while (left > 0) {
        const char *p = src->Data() + offset;
        unsigned n = RZCharLength_005D8570(p, left, encoding);
        sCharString_005D8570 ch_005D8570(p, n);
        charKey_005D8570.text.assign(ch_005D8570.text.begin(), ch_005D8570.text.end());
        tGlyphRef_005D8570<cGZGlyphTexture_005D8570> glyph;
        if (GetGlyphTexture_005D8570(&charKey_005D8570, &glyph))
            out->push_back(glyph);
        offset += n;
        left -= n;
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
