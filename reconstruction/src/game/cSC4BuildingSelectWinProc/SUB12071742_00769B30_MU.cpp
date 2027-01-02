#include <vector>
#include <algorithm>
#include <string>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct __declspec(novtable) ZIS_00769B30_00769B30 { virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class ZRS_00769B30_00769B30 : public ZIS_00769B30_00769B30, public std::string {
public:
    ZRS_00769B30_00769B30() : refCount(0) {}
    virtual ~ZRS_00769B30_00769B30() {}
    void Sprintf(const char *, ...);
    unsigned refCount;
};
struct Win { V64 V4 V1 virtual void Redraw(); };
extern "C" char FUN_009afe69_00769B30(Win *, unsigned, bool);
extern "C" char FUN_009afd9d_00769B30(Win *, unsigned, ZRS_00769B30_00769B30 *);
extern "C" char FUN_009aff88_00769B30(Win *, unsigned, int);
void RZSTLFree(void *block);
struct VecU_00769B30_00769B30 {
    unsigned *b, *e, *c;
    VecU_00769B30_00769B30(const VecU_00769B30_00769B30 &);
    ~VecU_00769B30_00769B30() { if (b) RZSTLFree(b); }
};
struct Mgr_00769B30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual const VecU_00769B30_00769B30 &Styles(); virtual void vfn_0x28(); virtual bool On(); virtual void vfn_0x30(); virtual int Cnt(); };
extern Mgr_00769B30 *DAT_00b43d24_00769B30;
inline bool HasStyle_00769B30_00769B30(unsigned id)
{
    VecU_00769B30_00769B30 v(DAT_00b43d24_00769B30->Styles());
    return std::find(v.b, v.e, id) != v.e;
}
struct Proc_00769B30 {
    void *p0, *p4, *p8; Win *win;
    void Enable();
    void ShowWindow();
};
#pragma code_seg(".text$00769B30")
void Proc_00769B30::ShowWindow()
{
    Mgr_00769B30 *m = DAT_00b43d24_00769B30;
    { Win *w = win; FUN_009afe69_00769B30(w, 0xebc61560, m->On()); }
    { Win *w = win; FUN_009afe69_00769B30(w, 0xcbc61559, !m->On()); }
    for (unsigned id = 0x2000; id <= 0x2003; ++id)
    {
        FUN_009afe69_00769B30(win, id, HasStyle_00769B30_00769B30(id));
    }
    Enable();
    ZRS_00769B30_00769B30 s;
    s.Sprintf("%d", m->Cnt());
    FUN_009afd9d_00769B30(win, 0xabc61589, &s);
    { Win *w = win; FUN_009aff88_00769B30(w, 0xabc61550, m->Cnt()); }
    win->Redraw();
}
#pragma code_seg()
