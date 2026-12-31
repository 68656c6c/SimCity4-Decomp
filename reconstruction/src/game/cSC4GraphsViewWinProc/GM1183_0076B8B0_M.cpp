#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct D_Child { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Set(int, int); };
struct D_Win { V16 V16 V4 V1 virtual bool Find(int id, int iid, D_Child** out); };
struct D_Proc { char unknown_0x00[0x14]; int sel; D_Win* win; void SelectOption(int opt); };
#pragma code_seg(".text$0076B8B0")
void D_Proc::SelectOption(int opt)
{
    D_Win* w = win;
    if (!w)
        return;
    D_Child* c;
    if (w->Find(sel + 0x4000, 0x8810, &c)) {
        c->Set(1, 0);
        c->Release();
    }
    if (win->Find(sel + 0x4100, 0x8810, &c)) {
        c->Set(1, 0);
        c->Release();
    }
    if (win->Find(opt + 0x4000, 0x8810, &c)) {
        c->Set(1, 1);
        c->Release();
    }
    if (win->Find(opt + 0x4100, 0x8810, &c)) {
        c->Set(1, 1);
        c->Release();
    }
}
#pragma code_seg()








